#include <iostream>
#include <meta>
#include <print>

#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"
#include "Reflection/ToString.hpp"


class TestingClass
{
public:
    float publicNoAnnotation{ -1.1f };
    [[=1]] [[=12]] float publicNoAccess{ 0.0f };
    [[=bae::Reflection::Access::Editable]]  float publicAccessEditable{ 1.1f };
    [[=bae::Reflection::Access::Constant]]  float publicAccessConstant{ 2.2f };
    [[=bae::Reflection::Access::Hidden]]  float publicAccessHidden{ 3.3f };
    [[=bae::Reflection::Access::Hidden]] [[=bae::Reflection::Access::Constant]] float publicAccessDouble{ 4.4f };

    [[nodiscard]] float GetPrivateFloat() const { return privateFloat; };
    void SetPrivateFloat(const float value) { privateFloat = value; };

private:
    float privateFloat{ 5.5f };
};

constexpr void AccessParsingExample();

int main(int, char*[])
{
    AccessParsingExample();

    std::cin.get();
    return 0;
}


template<std::meta::info VariableInfo>
constexpr auto PrintAccessData()
{
    constexpr bae::Reflection::Access access = bae::Reflection::ParseAccess<VariableInfo>();
    std::println("{} Access: {}", std::meta::identifier_of(VariableInfo), bae::Reflection::EnumToString(access));
};

constexpr void AccessParsingExample()
{
    std::println();

    PrintAccessData<^^TestingClass::publicNoAnnotation>();
    PrintAccessData<^^TestingClass::publicNoAccess>();
    PrintAccessData<^^TestingClass::publicAccessEditable>();
    PrintAccessData<^^TestingClass::publicAccessConstant>();
    PrintAccessData<^^TestingClass::publicAccessHidden>();
    // PrintAccessData<^^TestingClass::publicAccessDouble>();
}
