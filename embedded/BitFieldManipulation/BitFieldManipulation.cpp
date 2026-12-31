#include "BitFieldManipulation.hpp"

uint32_t setMode(uint32_t reg, uint8_t mode)
{
    const uint32_t mask = 0xF;
    const uint8_t mode_pos = 4;
    const uint32_t shifted_mask = mask << mode_pos;
    mode &= mask; // set bits 5-8 to 0 so that clock doesn't get overwritten
    const auto mode_long = 0xFFFF & (static_cast<uint32_t>(mode) << mode_pos);
    reg &= ~shifted_mask;
    reg |= mode_long;
    return reg;
}

uint8_t getClockDivider(uint32_t reg)
{
    const uint8_t field_pos = 8;
    uint32_t mask = 0xFF;
    uint32_t clock_divider = (reg >> field_pos) & mask;
    return static_cast<uint8_t>(clock_divider);
}

uint32_t setEnabled(uint32_t reg, bool enabled)
{
    const uint32_t mask = 0x01;
    if(enabled)
    {
        reg |= mask;
    }
    else
    {
        reg &= ~mask;
    }
    return reg;
}

uint32_t getArbitraryMask(uint8_t start_pos, uint8_t len, bool& success)
{
    success = false;
    uint32_t end_pos = start_pos + len;
    if(start_pos >= 32 || (end_pos) > 32)
    {
        success = false;
        return 0;
    }

    const uint32_t mask = len == 32 ? 0xFFFFFFFF : ((1 << len) - 1) << start_pos; // smear bits below len to 1 and shift as necessary
    success = true;
    return mask;
}

uint32_t setValue(uint32_t reg,
                    uint32_t value,
                    uint8_t len,
                    uint8_t start_pos,
                    bool& success)
{
    success = false;
    const auto mask = getArbitraryMask(start_pos, len, success);
    if(!success) return reg;

    reg &= ~mask;

    value = (value << start_pos) & mask;
    reg |= value;

    return reg;
}

uint32_t getValue(uint32_t reg,
                    uint8_t len,
                    uint8_t start_pos,
                    bool& success)
{
    success = false;
    const auto mask = getArbitraryMask(start_pos, len, success);
    if(!success) return reg;

    const uint32_t value = (reg &= mask) >> start_pos;
    return value;
}
