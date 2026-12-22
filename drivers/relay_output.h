#pragma once

#include "io_expander.h"
#include "../boards/relay_board.h"

#if defined(OS_RELAY_BOARD) || defined(OS_RELAY_OUTPUT_TEST)

// Presents onboard relays as the output half of a PCA9555, so the station code
// drives them exactly as it drives the official driver board. Bit 0 is zone 1.
class RelayOutput : public IOEXP {
public:
	explicit RelayOutput(const osboard::RelayBoard& board);
	uint16_t i2c_read(uint8_t reg) override;
	void i2c_write(uint8_t reg, uint16_t v) override;
private:
	void apply();
	const osboard::RelayBoard& board;
	uint8_t state = 0;
};

#endif
