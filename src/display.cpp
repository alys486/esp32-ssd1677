#include <cstring>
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