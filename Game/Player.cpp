#include "Player.hpp"

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>


#include <print>


using namespace Game;


Player::Player(const glm::vec3& velocity)
{
    Velocity = velocity;
    std::println("Player ctor, Velocity: {}", glm::to_string(Velocity));
}
 

glm::vec2 Player::GetPosition() const
{
	return Position;
}

void Player::SetPosition(const glm::vec2& position)
{
	Position = position;
}


float Player::GetDamage() const
{
    return Damage;
}

