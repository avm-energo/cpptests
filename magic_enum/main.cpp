#include <magic_enum/magic_enum.hpp>

#include <iostream>

enum Fruits
{
    APPLE = 0,
    BIRCH,
    WATERMELON,
    MELONE,
    GRAPE
};

int main(int argc, char *argv[])
{
    std::string fruit = "WATERMELON";
    std::string otherfruit = "TOMATO";

    std::cout << "The fruit is:" << magic_enum::enum_name(Fruits::GRAPE) << "\n";
    auto fruitEnumValue = magic_enum::enum_cast<Fruits>(fruit);
    if (fruitEnumValue.has_value())
    {
        std::cout << "The second fruit is:" << magic_enum::enum_name(fruitEnumValue.value());
        std::cout << ", it's index is:" << fruitEnumValue.value() << "\n";
    }
    fruitEnumValue = magic_enum::enum_cast<Fruits>(otherfruit);
    if (fruitEnumValue.has_value())
    {
        std::cout << "The third fruit is:" << magic_enum::enum_name(fruitEnumValue.value());
        std::cout << ", the valid index of the third fruit is:" << fruitEnumValue.value() << "\n";
    }
}
