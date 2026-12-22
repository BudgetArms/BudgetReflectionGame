#include <iostream>
#include <meta>
#include <print>

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>


#include "Reflection/Access.hpp"
#include "Reflection/ClassDefaults.hpp"
#include "Reflection/Category.hpp"
#include "Reflection/ToString.hpp"

#include "Player.hpp"


constexpr void ParsingCategoryAccesssExample();

int main(int, char*[])
{
    ParsingCategoryAccesssExample();

    return 0;
}


template<std::meta::info VariableInfo>
constexpr auto PrintCategoryAccessData()
{
    constexpr std::string_view category = bae::Reflection::ParseCategory<VariableInfo>();
    constexpr bae::Reflection::Access access = bae::Reflection::ParseAccess<VariableInfo>();

    std::println("{} in Category {} with Access: {}", 
        std::meta::identifier_of(VariableInfo), 
        category,
        bae::Reflection::EnumToString(access)
        );
};

constexpr void ParsingCategoryAccesssExample()
{
    std::println();

    PrintCategoryAccessData<^^Game::Player::Health>();
    PrintCategoryAccessData<^^Game::Player::MaxHealth>();
    PrintCategoryAccessData<^^Game::Player::Velocity>();
    
    // Get Health at runtime
    Game::Player player{};
    constexpr std::meta::info info = ^^Game::Player::Health;
    float health = player.*std::meta::extract<float Game::Player::*>(info);
    (void) health;
    std::println("Health: {}", health);

    // Get Health at (soon to be) Compile time
    // Class Constructor should be Constexpr to be able to use constexpr ClassDefaults (WIP-feature)
    auto playerDefaults = bae::Reflection::ClassDefaults<Game::Player>().Defaults;

    float healthDefault = playerDefaults.Health;
    std::println("Health Default: {}", healthDefault);

    glm::vec2 velocityDefault = playerDefaults.Velocity;
    std::println("Velocity Default: {}", glm::to_string(velocityDefault));


    /*
     // Position is a private member of the category 
    // player is an object, not a type
    PrintCategoryAccessData<^^playerDefaults.Position>(); // parse error in template argument list
     //*/
     
     /*
     constexpr auto context = std::meta::access_context::unchecked();
     static constexpr auto playerMembers = std::define_static_array(
        std::meta::nonstatic_data_members_of(^^Game::Player, context));
        
    static constexpr auto playerPrivateMembers = 
        std::define_static_array(playerMembers | std::views::filter([](std::meta::info member)
            {
                return std::meta::access_of(member) == std::meta::access_context::unchecked();
            })
        );

     PrintCategoryAccessData<playerPrivateMembers[0]>();
     */
}
