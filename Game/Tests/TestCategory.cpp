#include <iostream>
#include <meta>
#include <print>

#include "Reflection/Category.hpp"


class TestingClass
{
public:
    int publicNoAnnotation{ 5 };
    [[=bae::Reflection::Category{ "WorkingCategory" }]] float publicCategory{ 5 };
    [[=1]] [[=12]] std::string_view publicNoCategory{ "Reflection World!" };

    // Throws if two Categories when ParseCategory is called on it
    [[=bae::Reflection::Category("Hello")]] [[=bae::Reflection::Category("World")]]
    std::string_view publicDoubleCategory{ "Reflection World Double!" };
    // [[=bae::Reflection::Category("")]] std::string_view publicEmptyCategory{ "EmptyCategory" };
    // [[=bae::Reflection::Category("shit-?\\-")]] std::string_view publicSpecialSymbolsInvalid{ "SpecialInvalidSymbol" };
    [[=bae::Reflection::Category("Special Characters -_-")]] std::string_view publicSpecialSymbols{ "SpecialValid" };
    // [[=bae::Reflection::Category("-_-")]] std::string_view publicOnlySpecialSymbols{ "SpecialInvalid" };
    // [[=bae::Reflection::Category("Player||Health")]] std::string publicEmptySubCategory{ "EmptySubCategory" };
    // [[=bae::Reflection::Category("Emoji🥧")]] std::string publicEmojiCategory{ "EmojiCategory" };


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

    PrintCategoryData<^^TestingClass::publicNoAnnotation>();
    PrintCategoryData<^^TestingClass::publicCategory>();
    PrintCategoryData<^^TestingClass::publicNoCategory>();
    PrintCategoryData<^^TestingClass::publicNoCategory>();
    // PrintCategoryData<^^TestingClass::publicDoubleCategory>(); // commented bc 2 category, but only fails when parsing
    // PrintCategoryData<^^TestingClass::publicEmptyCategory>(); // commented bc category invalid
    // PrintCategoryData<^^TestingClass::publicSpecialSymbolsInvalid>(); // commented bc category invalid
    PrintCategoryData<^^TestingClass::publicSpecialSymbols>();
    // PrintCategoryData<^^TestingClass::publicOnlySpecialSymbols>(); // commented bc category invalid
    // PrintCategoryData<^^TestingClass::publicEmptySubCategory>();   // commented bc category invalid
    // PrintCategoryData<^^TestingClass::publicEmojiCategory>();      // commented bc category invalid
}
