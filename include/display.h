#include <cstdint>
#include "driver/spi_master.h"

#include "config.h"

#define BUSY_TIMEOUT_MS 30000 // 30 seconds.

enum class RefreshMode
{

    /**
     * Full refresh using OTP LUT (slowest, best quality, no ghosting)
     * Uses the built-in waveform from the controller's OTP memory.
     * Best for: Initial display, periodic ghost cleanup, high-quality images.
     */
    FULL,
    /**
     * Partial refresh using custom LUT (~1720ms, balanced)
     * Two-phase transitions for good contrast with faster update.
     * Best for: Reading, page turns, moderate update frequency.
     */
    PARTIAL,
    /**
     * Fast refresh using custom LUT (~300ms, fastest)
     * Single-phase transitions for maximum speed.
     * Best for: UI updates, scrolling, cursor movement.
     * May have slight ghosting on high-contrast transitions.
     */
    FAST
};

enum class DeepSleepMode
{
    // Normal deep sleep. RAM is NOT preserved.
    NORMAL = 0x00,
    // Deep sleep with RAM content preserved.
    PRESERVE_RAM = 0x01,
    // Deep sleep with RAM and analog circuit preserved.
    PRESERVE_RAM_AND_ANALOG = 0x03
};

class Display
{
    private:
        uint32_t busyTimeoutMs = BUSY_TIMEOUT_MS;
        bool busyPinActiveHigh;
        spi_device_handle_t spi;
        Config config;

        void deviceReset(uint8_t delayMs = 10);
        void busyWait(uint8_t delayMs);
        void clearRam()


    public:

        Display() {};
        ~Display() {};

        // IRQ callback
        void pre_transfer_callback(spi_transaction_t *t);


        void sendCommand(uint8_t command, bool keepCsAlive);
        void sendData(uint8_t *data, uint8_t len);
        void reset(uint8_t command);
        void sendCommand(uint8_t command);
        void setBusyTimeout(uint32_t timeoutMs);
        uint32_t getBusyTimeout();
        void setBusyPinActiveHigh(bool isActiveHigh);
        bool isBusyPinActiveHigh();
        void initDisplay(uint8_t delayMs);

};