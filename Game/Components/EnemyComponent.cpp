#include "EnemyCOmponent.hpp"


using namespace Game::Components;


glm::vec2 EnemyComponent::GetPosition() const
{
    return Position;
}

void EnemyComponent::SetPosition(const glm::vec2& position)
{
    Position = position;
}
