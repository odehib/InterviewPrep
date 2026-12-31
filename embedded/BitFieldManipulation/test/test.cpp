#include <cassert>
#include <cstdint>
#include <iostream>

#include "../BitFieldManipulation.hpp"

void setValueTest(uint32_t reg,
                    uint32_t input_value,
                    uint8_t len,
                    uint8_t start_pos)
{
    bool success = false;
    const auto old_value = getValue(reg, len, start_pos, success);
    assert(success);
    std::cout << "Original value set to " << old_value << ".\n";

    success = false;
    const auto new_reg = setValue(reg, input_value, len, start_pos, success);
    assert(success);
    std::cout << "Value set to " << input_value << ".\n";

    success = false;
    const auto new_value = getValue(new_reg, len, start_pos, success);
    assert(success);
    assert(input_value == new_value);
    std::cout << "New value matches input value " << input_value << ".\n";
}

void getMaskTest(uint8_t len, uint8_t start_pos, uint32_t expected_mask)
{
    bool success = false;
    const auto mask = getArbitraryMask(start_pos, len, success);
    assert(success);
    std::cout << "mask == " << std::hex << mask << "\n";
    std::cout << "expected mask == " << std::hex << expected_mask << "\n";
    assert(mask == expected_mask);
}

void getMaskFailureTest(uint8_t len, uint8_t start_pos)
{
    bool success = false;
    getArbitraryMask(start_pos, len, success);
    assert(!success);
}

int main(int argc, char ** argv)
{
    std::cout << "BIT FIELD MANIPULATION TESTS\n";
    std::cout << "============================\n";

    uint32_t reg = 0;
    uint32_t input_value = 0;
    uint8_t len = 0;
    uint8_t start_pos = 0;

    uint32_t expected_mask = 0;

    std::cout << "Mask Test 1\n";
    std::cout << "------------------------\n";
    
    std::cout << "bits 0-7: 0xFF\n";
    len = 8;
    start_pos = 0;
    expected_mask = 0xFF;
    getMaskTest(len, start_pos, expected_mask);

    std::cout << "Mask Test 2\n";
    std::cout << "------------------------\n";

    std::cout << "bits 10-18: 0x7FC00\n";
    len = 9;
    start_pos = 10;
    expected_mask = 0x7FC00;
    getMaskTest(len, start_pos, expected_mask);

    std::cout << "Mask Test 3\n";
    std::cout << "------------------------\n";
    len = 32;
    start_pos = 0;
    expected_mask = 0xFFFFFFFF;
    getMaskTest(len, start_pos, expected_mask);

    std::cout << "Mask Failure Test\n";
    std::cout << "------------------------\n";
    len = 10;
    start_pos = 28;
    getMaskFailureTest(len, start_pos);

    std::cout << "Set Value Test 1\n";
    std::cout << "------------------------\n";

    input_value = 0x10;
    len = 8;
    start_pos = 0;

    setValueTest(reg,
                input_value,
                len,
                start_pos);


    std::cout << "Set Value Test 2\n";
    std::cout << "------------------------\n";

    input_value = 0xF;
    len = 4;
    start_pos = 16;

    setValueTest(reg,
                input_value,
                len,
                start_pos);

    return 0;
}
