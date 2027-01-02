#include "Base/TestFunctions.hpp"
#include "Components/EnemyComponent.hpp"
#include "Components/PlayerComponent.hpp"


namespace Game {}

int main(int, char*[])
{
    Tests::PrintParsedNamespace<^^Game, true>();
    return 0;
}
