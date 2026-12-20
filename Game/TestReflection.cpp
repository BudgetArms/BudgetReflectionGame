#include <iostream>
#include <meta>
#include <print>

#include "Reflection/Category.hpp"


class TestingClass
{
public:
    int publicNoAnnotation{ 5 };
    [[=bae::Reflection::Category{ "cool" }]] float publicCategory{ 5 };
    [[=1]] [[=12]] std::string_view publicNoCategory{ "Reflection World!" };

    // Throws if two Categories when ParseCategory is called on it
    [[=bae::Reflection::Category("Hello")]] [[=bae::Reflection::Category("World")]]
    std::string_view publicDoubleCategory{ "Reflection World Double!" };
    [[=bae::Reflection::Category("shit-?\\-")]] std::string_view publicSpecialSymbolsInvalid{ "SpecialInvalidSymbol" };
    [[=bae::Reflection::Category("shit-_-")]] std::string_view publicSpecialSymbols{ "SpecialValid" };
    [[=bae::Reflection::Category("e-_-")]] std::string_view publicOnlySpecialSymbols{ "SpecialInvalid" };
    [[=bae::Reflection::Category("Player||Health")]] std::string publicThisShouldBeInvalid{ "ShouldBeInvalid" };
    [[=bae::Reflection::Category("")]] std::string publicEmptyCategory{ "EmptyCategory" };

    int GetPrivateInt() const { return privateInt; };
    void SetPrivateInt(int integer) { privateInt = integer; };

private:
    int privateInt{ 10 };
};

constexpr void CategoryParsingExample();

int main(int, char*[])
{
    CategoryParsingExample();

    std::cin.get();
    return 0;
}


template<std::meta::info VariableInfo>
constexpr auto PrintCategoryData()
{
    constexpr std::string_view category = bae::Reflection::ParseCategory<VariableInfo>();
    std::println("{} Category: {}", std::meta::identifier_of(VariableInfo), category);
};

constexpr void CategoryParsingExample()
{
    std::println();

    // PrintCategoryData<^^TestingClass::publicNoAnnotation>();
    // PrintCategoryData<^^TestingClass::publicCategory>();
    // PrintCategoryData<^^TestingClass::publicNoCategory>();
    // PrintCategoryData<^^TestingClass::publicNoCategory>();
    // PrintCategoryData<^^TestingClass::publicDoubleCategory>();
    // PrintCategoryData<^^TestingClass::publicSpecialSymbols>();
    // PrintCategoryData<^^TestingClass::publicOnlySpecialSymbols>();
    // PrintCategoryData<^^TestingClass::publicThisShouldBeInvalid>();
}
