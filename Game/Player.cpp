#include "Player.hpp"

#include <print>


using namespace Game;


Player::Player()
{
    std::println("Player ctor");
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

