#include <print>

#include "Enemy.hpp"
#include "Player.hpp"
#include "Base/TestFunctions.hpp"


namespace Game {}

int main(int, char*[])
{
    Test::PrintParsedNamespace<^^Game>();
    return 0;
}
