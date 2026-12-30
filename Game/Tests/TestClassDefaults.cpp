#include <iostream>
#include <meta>
#include <print>

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Reflection/ClassDefaults.hpp"


constexpr void ClassDefaultsExample();

int main(int, char*[])
{
    ClassDefaultsExample();
    return 0;
}


class Widget
{
public:
    constexpr Widget(int id_) : id(id_) {}

private:
    int id;
    int width  = 100;
    int height = 50;
    glm::vec2 position;
    int* pointer;
};


constexpr void ClassDefaultsExample()
{
    std::println();

    /*
     * this works and compiles, but due int* pointer not being default initialized
     * and the ClassDefaults implementation, it mentions 
     * "Local variable widgetDefaults did not evaluate to a constant: uninitialized value"
     * but it still compiles, but show squiggly error lines under 'widgetDefaults'
    */
    constexpr bae::Reflection::ClassDefaults<Widget> widgetDefaults;
    static_assert(
        widgetDefaults.id == 0
        && widgetDefaults.width == 100
        && widgetDefaults.height == 50
        && widgetDefaults.position == glm::vec2(0, 0)
        && widgetDefaults.pointer == nullptr,
        "WidgetDefault doesn't match class"
    );
}
