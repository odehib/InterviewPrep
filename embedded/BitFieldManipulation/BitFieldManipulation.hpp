#ifndef BITFIELDMANIPULATION_HPP
#define BITFIELDMANIPULATION_HPP

#include <cstdint>

uint32_t setMode(uint32_t reg, uint8_t mode);
uint8_t getClockDivider(uint32_t reg);
uint32_t setEnabled(uint32_t reg, bool enabled);
uint32_t getArbitraryMask(uint8_t start_pos, uint8_t len, bool& success);
uint32_t setValue(uint32_t reg,
                    uint32_t value,
                    uint8_t len,
                    uint8_t start_pos,
                    bool& success);
uint32_t getValue(uint32_t reg,
                    uint8_t len,
                    uint8_t start_pos,
                    bool& success);

#endif // BITFIELDMANIPULATION_HPP
