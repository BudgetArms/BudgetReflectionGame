#include "PlayerComponent.hpp"

#include <print>


#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>


#include "Core/GameObject.hpp"


using namespace Game::Components;


PlayerComponent::PlayerComponent(bae::GameObject& owner, const glm::vec3& velocity) :
    Component(owner)
{
    Velocity = velocity;
    std::println("Player ctor, Velocity: {}", glm::to_string(Velocity));
}


glm::vec2 PlayerComponent::GetPosition() const
{
    return Position;
}

void PlayerComponent::SetPosition(const glm::vec2& position)
{
    Position = position;
}


float PlayerComponent::GetDamage() const
{
    return Damage;
}
