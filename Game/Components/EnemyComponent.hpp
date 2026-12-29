#pragma once

#include <glm/glm.hpp>

#include "Components/Component.hpp"
#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"


namespace Game::Components
{
    class EnemyComponent : public bae::Component
    {
    public:
        constexpr explicit EnemyComponent(bae::GameObject& owner) :
            Component(owner),
            Health{ 40.f }
        {
        }

        [[nodiscard]] glm::vec2 GetPosition() const;
        void SetPosition(const glm::vec2& position);

        [[=bae::Reflection::Access::Editable]] [[=bae::Reflection::Category("Enemy|Health")]] float Health{ 50.f };
        [[=bae::Reflection::Access::Constant]] [[=bae::Reflection::Category("Enemy|Health")]] float MaxHealth{ 60.f };

        [[=bae::Reflection::Category("Target")]] glm::vec2 TargetPosition{ 10.f, 20.f };

    private:
        [[=bae::Reflection::Access::Editable]] [[=bae::Reflection::Category("Enemy")]] glm::vec2 Position{ 5.f, 10.f };
    };
}
