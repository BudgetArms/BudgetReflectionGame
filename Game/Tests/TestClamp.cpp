#include <print>

#include "Reflection/Clamp.hpp"


class TestClamp
{
public:
    int noClampintVariable{};
    [[=bae::Reflection::Clamp(-1, 1)]] int intVariable{};
    [[=bae::Reflection::Clamp(-2.f, 2.f)]] float floatVariable{};
    [[=bae::Reflection::Clamp(-3.0, 3.0)]] double doubleVariable{};
    [[=bae::Reflection::Clamp(-4.f, 4.f)]] [[=bae::Reflection::Clamp(-4.5f, 4.5f)]] float doubleClampFloatVariable{};
    [[=bae::Reflection::Clamp(-5, 5)]] double incorrectClampTypeDoubleVariable{};
};

constexpr void ParseClampExample();

int main(int, char*[])
{
    ParseClampExample();
    return 0;
}

constexpr void ParseClampExample()
{
    // Runs
    bae::Reflection::ParseClamp<^^TestClamp::noClampintVariable>();
    bae::Reflection::ParseClamp<^^TestClamp::intVariable>();
    bae::Reflection::ParseClamp<^^TestClamp::floatVariable>();
    bae::Reflection::ParseClamp<^^TestClamp::doubleVariable>();

    // Doesn't run, by design, because they are incorrect
    // bae::Reflection::ParseClamp<^^TestClamp::doubleClampFloatVariable>();
    // bae::Reflection::ParseClamp<^^TestClamp::incorrectClampTypeDoubleVariable>();

    std::println("Successfully Parsed Clamp Members");
}
