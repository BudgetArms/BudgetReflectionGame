#pragma once

#include <glm/glm.hpp>

#include "Components/Component.hpp"
#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"


namespace Game::Components
{
    class [[=bae::Reflection::Access::Editable]] PlayerComponent : public bae::Component
    {
    public:
        explicit PlayerComponent(bae::GameObject& gameObject, const glm::vec3& velocity = {});

        [[nodiscard]] glm::vec2 GetPosition() const;
        void SetPosition(const glm::vec2& position);

        [[nodiscard]] float GetDamage() const;

        [[=bae::Reflection::Access::Editable]] [[=bae::Reflection::Category("Player|Health")]] float Health{ 75.f };
        [[=bae::Reflection::Access::Constant]] [[=bae::Reflection::Category("Player|Health")]] float MaxHealth{ 100.f };

        [[=bae::Reflection::Access::Constant]] [[=bae::Reflection::Category("Player")]] glm::vec3 Velocity
        {
            0.1f, 0.2f, 0.3f
        };

    private:
        [[=bae::Reflection::Access::Editable]] [[=bae::Reflection::Category("Player")]] glm::vec2 Position{ 5.f, 10.f };
        [[=bae::Reflection::Access::Editable]] [[=bae::Reflection::Category("Player|Attack")]] float Damage{ 20.f };
    };
}
