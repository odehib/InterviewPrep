uint32_t setMode(uint32_t reg, uint8_t mode)
{
    const uint32_t mask = 0xF;
    const uint8_t mode_pos = 4;
    const uint32_t shifted_mask = mask << mode_pos;
    mode |= mask; // set bits 5-8 to 0 so that clock doesn't get overwritten
    const auto mode_long = 0xFFFF & (static_cast<uint32_t>(mode) << mode_pos);
    reg &= ~shifted_mask;
    reg |= mode_long;
    return reg;
}

uint8_t getClockDivider(uint32_t reg)
{
    const uint8_t field_pos = 8;
    const uint32_t mask = 0xFF << field_pos;
    reg &= mask;
    reg = reg >> field_pos;
    reg &= 0xFF;
    return static_cast<uint8_t>(reg);
}

uint32_t setEnabled(uint32_t reg, bool enabled)
{
    const uint32_t mask = enabled ? 0x01 : 0;
    reg |= mask;
    return reg;
}

uint32_t setValue(uint32_t reg,
                    uint32_t value,
                    uint8_t len,
                    uint8_t pos,
                    bool& success)
{
    success = false;
    if(pos >= 32 || (pos+len) > 32)
    {
        return reg;
    }

    uint32_t mask = 0;
    for(size_t bit = 0; bit < len; bit++)
    {
        mask |= 1 << bit;
    }

    mask = mask << pos;
    reg &= ~mask;

    value = value << pos;
    value &= mask;

    reg |= value;
    success = true;
    return reg;
}