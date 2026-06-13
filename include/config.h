#include <cstdint>

struct Dimensions
{
    // Number of rows (height in pixels, corresponds to gate outputs)
    uint16_t rows;
    // Number of columns (width in pixels, corresponds to source outputs)
    uint16_t cols;
};

enum class Rotation
{
    // NOTE: All rotations are clockwise.
    ROTATE0,
    ROTATE90,
    ROTATE180,
    ROTATE270
};

enum class RamXAddressing
{
    AS_PIXELS, // X address is in pixels.
    AS_BYTES   // X address is in bytes.
};

struct Config
{
    Dimensions dimensions = {800, 480};
    Rotation rotation = Rotation::ROTATE0;
    uint8_t booster_soft_start[5] = {0xAE, 0xC7, 0xC3, 0xC0, 0x40};
    uint8_t gate_scanning = 0x02;
    uint8_t border_waveform = 0x01;
    uint8_t vcom = 0x3C;
    uint8_t data_entry_mode = 0x01;
    RamXAddressing ram_x_addressing = RamXAddressing::AS_PIXELS;
    bool ram_y_inverted = false;
    uint8_t display_update_ctrl2_full = 0xF7;
    uint8_t display_update_ctrl2_partial = 0xC7;
    uint8_t display_update_ctrl2_fast = 0xC7;
    uint8_t display_update_power_on = 0xC0;
    uint8_t display_update_power_off = 0x03;
    uint8_t clear_bw_value = 0xFF;
    uint8_t clear_red_value = 0x00;
    uint8_t temp_sensor_control = 0x80;
    bool has_red_plane = false;
};
