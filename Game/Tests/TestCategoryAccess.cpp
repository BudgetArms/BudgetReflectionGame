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

#include "../Components/EnemyComponent.hpp"
#include "../Components/PlayerComponent.hpp"


constexpr void ParsingCategoryAccessExample();

int main(int, char*[])
{
    ParsingCategoryAccessExample();
    return 0;
}


template<std::meta::info VariableInfo>
constexpr auto PrintCategoryAccessData()
{
    constexpr std::string_view category      = bae::Reflection::ParseCategory<VariableInfo>();
    constexpr bae::Reflection::Access access = bae::Reflection::ParseAccess<VariableInfo>();

    std::println("{} in Category {} with Access: {}",
                 std::meta::identifier_of(VariableInfo),
                 category,
                 bae::Reflection::EnumToString(access)
    );
};

constexpr void ParsingCategoryAccessExample()
{
    std::println();

    namespace gc = Game::Components;

    PrintCategoryAccessData<^^gc::PlayerComponent::Health>();
    PrintCategoryAccessData<^^gc::PlayerComponent::MaxHealth>();
    PrintCategoryAccessData<^^gc::PlayerComponent::Velocity>();

    // Get Health at runtime
    bae::GameObject owner{ "Owner" };
    gc::PlayerComponent player{ owner, glm::vec3(1.f, 2.f, 3.f) };
    constexpr std::meta::info info = ^^gc::PlayerComponent::Health;
    float health                   = player.*std::meta::extract<float gc::PlayerComponent::*>(info);
    (void)health;
    std::println("Health: {}", health);

    // Get Player Health at Runtime, due Player Constructor not being constexpr
    auto playerDefaults = bae::Reflection::ClassDefaults<gc::PlayerComponent>{};

    float playerHealthDefault = playerDefaults.Health;
    std::println("Player Health Default: {}", playerHealthDefault);

    const glm::vec2 playerVelocityDefault = playerDefaults.Velocity;
    std::println("Player Velocity Default: {}", glm::to_string(playerVelocityDefault));


    std::println();


    // Get Enemy Health at Compile time
    constexpr auto enemyDefaults = bae::Reflection::ClassDefaults<gc::EnemyComponent>{};

    constexpr float enemyHealthDefault = enemyDefaults.Health;
    std::println("Enemy Health Default: {}", enemyHealthDefault);

    constexpr glm::vec2 enemyTargetPositionDefault = enemyDefaults.TargetPosition;
    std::println("Enemy TargetPosition Default: {}", glm::to_string(enemyTargetPositionDefault));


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
