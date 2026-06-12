// System control commands

/// Soft reset command (0x12)
///
/// Resets the controller to default state. Must wait for BUSY low after issuing.
#define CMD_SOFT_RESET: 0x12

/// Booster soft-start control command (0x0C)
///
/// Controls the power-on sequence of the booster circuit.
/// Requires 5 bytes of data.
#define CMD_BOOSTER_SOFT_START: 0x0C

/// Driver output control command (0x01)
///
/// Sets the number of gate outputs (rows) and scanning direction.
/// Requires 3 bytes: [rows-1 (LSB), rows-1 (MSB), scanning mode]
#define CMD_DRIVER_OUTPUT_CONTROL: 0x01

/// Border waveform control command (0x3C)
///
/// Controls the border color and transition behavior.
/// Requires 1 byte of data.
#define CMD_BORDER_WAVEFORM: 0x3C

/// Temperature sensor control command (0x18)
///
/// Selects internal or external temperature sensor for optimal refresh timing.
/// Requires 1 byte: 0x80 = internal, 0x48 = external
#define CMD_TEMP_SENSOR_CONTROL: 0x18

// RAM and data commands

/// Data entry mode command (0x11)
///
/// Controls the address counter auto-increment direction.
/// Requires 1 byte:
/// - Bit 0 (ID0): X direction (0=decrement, 1=increment)
/// - Bit 1 (ID1): Y direction (0=decrement, 1=increment)
/// - Bit 2 (AM): Address counter direction (0=X, 1=Y)
#define CMD_DATA_ENTRY_MODE: 0x11

/// Set RAM X address range command (0x44)
///
/// Sets the X (column) address range for RAM access.
/// Requires 4 bytes: [start_LSB, start_MSB, end_LSB, end_MSB]
#define CMD_SET_RAM_X_RANGE: 0x44

/// Set RAM Y address range command (0x45)
///
/// Sets the Y (row) address range for RAM access.
/// Requires 4 bytes: [start_LSB, start_MSB, end_LSB, end_MSB]
#define CMD_SET_RAM_Y_RANGE: 0x45

/// Set RAM X address counter command (0x4E)
///
/// Sets the X address counter to specific value.
/// Requires 2 bytes: [address_LSB, address_MSB]
#define CMD_SET_RAM_X_COUNTER: 0x4E

/// Set RAM Y address counter command (0x4F)
///
/// Sets the Y address counter to specific value.
/// Requires 2 bytes: [address_LSB, address_MSB]
#define CMD_SET_RAM_Y_COUNTER: 0x4F

/// Write to BW RAM (current frame) command (0x24)
///
/// Writes black/white pixel data to the current frame buffer.
/// Bit=0: Black, Bit=1: White
/// Requires pixel data bytes (width * height / 8).
#define CMD_WRITE_RAM_BW: 0x24

/// Write to RED RAM (used for fast refresh) command (0x26)
///
/// Writes red pixel data to the red frame buffer.
/// Bit=1: Red color (overrides BW for that pixel)
/// Requires pixel data bytes (width * height / 8).
#define CMD_WRITE_RAM_RED: 0x26

/// Auto write BW RAM command (0x46)
///
/// Automatically fills the entire BW RAM with a single byte value.
/// Requires 1 byte fill value.
#define CMD_AUTO_WRITE_BW_RAM: 0x46

/// Auto write RED RAM command (0x47)
///
/// Automatically fills the entire RED RAM with a single byte value.
/// Requires 1 byte fill value.
#define CMD_AUTO_WRITE_RED_RAM: 0x47

// Display update commands

/// Display update control 1 command (0x21)
///
/// Controls which RAM sources are used for display update.
/// Requires 1 byte: 0x00 = normal (both), 0x40 = bypass RED
#define CMD_DISPLAY_UPDATE_CTRL1: 0x21

/// Display update control 2 command (0x22)
///
/// Controls the display update sequence (power on/off, load LUT, etc).
/// Values are panel-specific prefer configuring them via [`crate::Config`].
/// Requires 1 byte with bit flags:
/// - 0x01: Enable clock
/// - 0x02: Enable analog
/// - 0x04: Load temperature value
/// - 0x08: Load LUT
/// - 0x10: Initial display (disable bypass)
/// - 0x20: Pattern display (refresh)
/// - 0x40: Disable analog
/// - 0x80: Disable clock
#define CMD_DISPLAY_UPDATE_CTRL2: 0x22

/// Master activation command (0x20)
///
/// Triggers the display update sequence. BUSY goes high during update.
#define CMD_MASTER_ACTIVATION: 0x20

/// Normal mode - compare RED vs BW for partial updates
///
/// Used with DISPLAY_UPDATE_CTRL1 to enable both RAM sources.
#define CMD_CTRL1_NORMAL: 0x00

/// Bypass RED RAM (treat as 0) - for full refresh
///
/// Used with DISPLAY_UPDATE_CTRL1 to ignore RED RAM for
/// full black/white refresh.
#define CMD_CTRL1_BYPASS_RED: 0x40

// Power and LUT commands

/// Write LUT command (0x32)
///
/// Loads a custom Look-Up Table (waveform) for the display update.
/// Requires 112 bytes for SSD1677.
#define CMD_WRITE_LUT: 0x32

/// Gate voltage command (0x03)
///
/// Sets the gate driving voltage (VGH).
/// Requires 1 byte.
#define CMD_GATE_VOLTAGE: 0x03

/// Source voltage command (0x04)
///
/// Sets the source driving voltages (VSH1, VSH2, VSL).
/// Requires 3 bytes.
#define CMD_SOURCE_VOLTAGE: 0x04

/// Write VCOM command (0x2C)
///
/// Sets the VCOM voltage for common electrode.
/// Requires 1 byte.
#define CMD_WRITE_VCOM: 0x2C

/// Write temperature command (0x1A)
///
/// Writes temperature value for refresh timing (in 1/16°C units).
/// Requires 2 bytes.
#define CMD_WRITE_TEMP: 0x1A

// Power management commands

/// Deep sleep command (0x10)
///
/// Enters ultra-low power mode. Only soft reset can wake.
/// Requires 1 byte: 0x01 = enter deep sleep
#define CMD_DEEP_SLEEP: 0x10