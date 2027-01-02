#include <print>

#include "Base/TestFunctions.hpp"
#include "Reflection/Clamp.hpp"


class TestClamp
{
public:
    int noClampIntVariable{};
    [[=bae::Reflection::Clamp(-1, 1)]] int intVariable{};
    [[=bae::Reflection::Clamp(-2.f, 2.f)]] float floatVariable{};
    [[=bae::Reflection::Clamp(-3.0, 3.0)]] double doubleVariable{};
    [[=bae::Reflection::Clamp(-4.f, 4.f)]] [[=bae::Reflection::Clamp(-4.5f, 4.5f)]] float doubleClampFloatVariable{};
    [[=bae::Reflection::Clamp(-5, 5)]] double incorrectClampTypeDoubleVariable{};
    // [[=bae::Reflection::Clamp(6, -6)]] int minBiggerClampTypeIntVariable{}; // commented bc clamp is invalid
};

constexpr void ParseClampExample();

int main(int, char*[])
{
    ParseClampExample();
    return 0;
}

constexpr void ParseClampExample()
{
    Tests::PrintParsedClamp<^^TestClamp::noClampIntVariable>();
    Tests::PrintParsedClamp<^^TestClamp::intVariable>();
    Tests::PrintParsedClamp<^^TestClamp::floatVariable>();
    Tests::PrintParsedClamp<^^TestClamp::doubleVariable>();

    // Tests::PrintParsedClamp<^^TestClamp::doubleClampFloatVariable>();         // commented bc Clamp invalid
    // Tests::PrintParsedClamp<^^TestClamp::incorrectClampTypeDoubleVariable>(); // commented bc Clamp invalid
    // Tests::PrintParsedClamp<^^TestClamp::minBiggerClampTypeIntVariable>();    // commented bc Clamp invalid

    std::println("Successfully Parsed Clamp Members");
}
