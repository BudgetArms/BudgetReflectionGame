#include <iostream>
#include <meta>
#include <print>

#include "Reflection/Category.hpp"


class TestingClass
{
public:
    int publicInt{ 5 };
    [[=bae::Reflection::Category{ "cool" }]] float publicFloat{ 5 };
    [[=1]] [[=12]] std::string_view publicString{ "Reflection World!" };

    // Throws if two Categories when ParseCategory is called on it
    [[=bae::Reflection::Category("Hello")]] [[=bae::Reflection::Category("World")]]
    std::string_view publicStringDouble{ "Reflection World Double!" };

    [[=bae::Reflection::Category("shit-?\\-")]] std::string_view publicSpecialSymbols{ "Special Symbols" };

    int GetPrivateInt() const { return privateInt; };
    void SetPrivateInt(int integer) { privateInt = integer; };

private:
    int privateInt{ 10 };
};

constexpr void CategoryTest();

int main(int, char*[])
{
    CategoryTest();

    std::cin.get();
    return 0;
}


template<std::meta::info VariableInfo>
constexpr auto PrintCategoryData()
{
    constexpr std::string_view category = bae::Reflection::ParseCategory<VariableInfo>();
    std::println("{} Category: {}", std::meta::identifier_of(VariableInfo), category);
};

constexpr void CategoryTest()
{
    std::println();

    PrintCategoryData<^^TestingClass::publicFloat>();
    PrintCategoryData<^^TestingClass::publicInt>();
    PrintCategoryData<^^TestingClass::publicString>();
    // PrintCategoryData<^^TestingClass::publicStringDouble>();
    PrintCategoryData<^^TestingClass::publicSpecialSymbols>();
}
