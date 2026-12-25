#include <print>

#include "Reflection/Namespaces.hpp"


#include "Enemy.hpp"
#include "Player.hpp"


constexpr void ParsingNamespacesExample();

namespace Game {}

int main(int, char*[])
{
    ParsingNamespacesExample();
    return 0;
}


constexpr void ParsingNamespacesExample()
{
    std::println();
    bae::Reflection::ParseNamespace<^^Game>();
    std::println();
}
