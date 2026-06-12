#include <cstdint>
#include "driver/spi_master.h"


class Display
{
    private:
        uint32_t busyTimeoutMs;

    public:
        spi_device_handle_t spi;

        Display(void) {};
        ~Display(void) {};


        void sendCommand(uint8_t command, bool keepCsAlive);
        void sendData(uint8_t *data, uint8_t len);
        void reset(uint8_t command);
        void busyWait(uint8_t command);
        void sendCommand(uint8_t command);
        void setBusyTimeout(uint32_t timeoutMs);
        uint32_t getBusyTimeout(void);
        void setBusyPinActiveHigh(bool isActiveHigh);
        bool isBusyPinActiveHigh(void);
        void initDisplay(void);

};