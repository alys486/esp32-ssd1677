#include <cstring>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "commands.h"

#include "display.h"



void Display::sendCommand(uint8_t command, bool keepCsAlive = false)
{
    esp_err_t ret;
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = 8; // in bits.
    t.tx_buffer = &command;
    t.user = (void *)0; // Set D/C pin to 0.
    if (keepCsAlive)
    {
        t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    }
    ret = spi_device_polling_transmit(this->spi, &t);
    assert(ret == ESP_OK);
}

void Display::sendData(uint8_t *data, uint8_t len)
{
    esp_err_t ret;
    spi_transaction_t t;

    if (len == 0)
    {
        return; // Nothing to do.
    }

    memset(&t, 0, sizeof(t));
    t.length = len * 8; // in bits, so multiply by 8.
    t.tx_buffer = data;
    t.user = (void *)1; // Set D/C pin to 1.
    ret = spi_device_polling_transmit(this->spi, &t);
    assert(ret == ESP_OK);
}

//This function is called (in irq context!) just before a transmission starts. It will
//set the D/C line to the value indicated in the user field.
void Display::pre_transfer_callback(spi_transaction_t *t)
{
    int dc = (int)t->user;
    gpio_set_level(PIN_NUM_DC, dc);
}

void Display::deviceReset(uint8_t delayMs = 10)
{
    // Reset sequence: LOW -> wait 10ms -> HIGH -> wait 10ms
    gpio_set_level(PIN_NUM_RST, 0)
    vTaskDelay(pdMS_TO_TICKS(delayMs)); // Use vTaskDelay for RTOS compatibility.
    gpio_set_level(PIN_NUM_RST, 1)
    vTaskDelay(pdMS_TO_TICKS(delayMs));
}

void Display::reset(uint8_t delayMs = 10)
{
    this->deviceReset(delayMs);
    this->sendCommand(CMD_SOFT_RESET);
    this->busyWait(delayMs);
    this->initDisplay(delayMs);
}

void Display::busyWait(uint8_t delayMs)
{
    uint32_t iterations = 0;
    uint32_t timeout_ms = this->busyTimeoutMs;
    bool isBusy;

    while(1)
    {
       isBusy = this->busyPinActiveHigh(); 
    }
}

void Display::setBusyTimeout(uint32_t timeoutMs)
{
    this->busyTimeoutMs = timeoutMs;
}

uint32_t Display::getBusyTimeout()
{
    return this->busyTimeoutMs;
}

void Display::setBusyPinActiveHigh(bool isActiveHigh)
{
    this->busyPinActiveHigh = isActiveHigh;
}

bool Display::isBusyPinActiveHigh()
{
    return this->busyPinActiveHigh;
}

void Display::initDisplay()
{
    // TODO grab mutex for spi since we're holding CS high 
    this->sendCommand(CMD_TEMP_SENSOR_CONTROL, true);
    this->sendData(this->config.temp_sensor_control);

    this->sendCommand(CMD_BOOSTER_SOFT_START);
    this->sendData(&(this->config.booster_soft_start));

    this->sendCommand(CMD_DRIVER_OUTPUT_CONTROL);
    uint16_t rows = this->config.dimensions.rows;
    uint8_t rowData =
        [
            (uint8_t)((rows - 1) % 256),
            (uint8_t)((rows - 1) / 256),
            this->config.gate_scanning;
        ]
    this->sendData(&rowData);

    this->sendCommand(CMD_BORDER_WAVEFORM);
    this->sendData(&(this->config.border_waveform));

    this->sendCommand(CMD_WRITE_VCOM);
    this->sendData(&(this->config.vcom));

    // Clear ram to white.
    this->clearRam(); // TODO add delay arg
}

void Display::clearRam()
{
    this->sendCommand(CMD_AUTO_WRITE_BW_RAM);
    this->sendData(&(self->config.clear_bw_value));
    this->busyWait(); // TODO fill in arg for delay

    if(this->hasRedPlane())
    {
        this->sendCommand(CMD_AUTO_WRITE_RED_RAM);
        this->sendData(&(self->config.clear_red_value));
        this->busyWait(); // TODO fill in arg for delay
    }
}