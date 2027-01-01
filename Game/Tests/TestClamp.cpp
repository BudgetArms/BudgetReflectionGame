#include <print>

#include "Reflection/Clamp.hpp"


class TestClamp
{
public:
    [[=bae::Reflection::Clamp(3.f, 5.f)]] int intVariable{};
    [[=bae::Reflection::Clamp(3.f, 5.f)]] float floatVariable{};
};

constexpr void ParseClampExample();

int main(int, char*[])
{
    ParseClampExample();
    return 0;
}

constexpr void ParseClampExample()
{
    // bae::Reflection::ParseClamp<^^TestClamp::intVariable>();
    bae::Reflection::ParseClamp<^^TestClamp::floatVariable>();

    std::println("Successfully Parse Clamp Members");
}
