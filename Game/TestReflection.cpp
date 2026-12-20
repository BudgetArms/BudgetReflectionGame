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


constexpr void CategoryTest()
{
    std::println();

    // constexpr auto PrintCategoryData = [&](std::meta::info variableInfo)
    // {
    //     constexpr std::string_view categoryFloat = bae::Reflection::ParseCategory<variableInfo>();
    //     // Substitution failed with Reflection = <empty>
    //     std::println("{} Category: {}", std::meta::identifier_of(variableInfo), categoryFloat);
    // };


    constexpr std::meta::info variableReflectionFloat = ^^TestingClass::publicFloat;
    constexpr std::string_view categoryFloat          = bae::Reflection::ParseCategory<variableReflectionFloat>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionFloat), categoryFloat);

    constexpr std::meta::info variableReflectionInt = ^^TestingClass::publicInt;
    constexpr std::string_view categoryInt          = bae::Reflection::ParseCategory<variableReflectionInt>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionInt), categoryInt);

    constexpr std::meta::info variableReflectionString = ^^TestingClass::publicString;
    constexpr std::string_view categoryString          = bae::Reflection::ParseCategory<variableReflectionString>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionString), categoryString);

    // constexpr std::meta::info variableReflectionStringDouble = ^^TestingClass::publicStringDouble;
    // constexpr std::string_view categoryStringDouble = bae::Reflection::ParseCategory<variableReflectionStringDouble>();
    // std::println("{} Category: {}", std::meta::identifier_of(variableReflectionStringDouble),
    //              categoryStringDouble);
}
