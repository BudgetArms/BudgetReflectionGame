#include <algorithm>
#include <array>
#include <meta>
#include <print>
#include <vector>

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Reflection/ClassDefaults.hpp"


constexpr void ClassDefaultsWidgetExample();

int main(int, char*[])
{
    ClassDefaultsWidgetExample();
    return 0;
}


class WidgetConstexpr
{
public:
    constexpr WidgetConstexpr(int id_) : id(id_) {}

private:
    int id;
    int width  = 100;
    int height = 50;
    glm::vec2 position;
    int emptyIntArray[10];
    int IntArray[2]{ 4, 3 };
    char characters[5]{ "char" };
    // std::string EmptyName;                           // returns error
    // std::string Name{ "name" };                      // returns error
    std::vector<float> EmptyFloatVector; // doesn't return error
    // std::vector<float> FloatVector{ 1, 2, 3, 4, 5 }; // returns error
    std::array<float, 0> EmptyFloatArray;
    std::array<float, 10> FloatArray{ 1.f };
};


class Widget
{
public:
    Widget(int id_) : id(id_) {}

private:
    int id;
    int width  = 100;
    int height = 50;
    glm::vec2 position;
    int emptyIntArray[10];
    int IntArray[2]{ 4, 3 };
    char characters[5]{ "char" };
    std::string EmptyName;
    std::string Name{ "name" };
    std::vector<float> EmptyFloatVector;
    std::vector<float> FloatVector{ 1, 2, 3, 4, 5 };
    std::array<float, 0> EmptyFloatArray;
    std::array<float, 10> FloatArray{ 1.f };
};


constexpr void ClassDefaultsWidgetExample()
{
    /*
     * this works and compiles, but due int* pointer not being default initialized
     * and the ClassDefaults implementation, it mentions 
     * "Local variable widgetDefaults did not evaluate to a constant: uninitialized value"
     * but it still compiles, but show squiggly error lines under 'widgetDefaults'
    */

    constexpr auto isZeroInitialized = [](const auto& array) constexpr
    {
        return std::ranges::all_of(array, [](const auto& value) constexpr
        {
            return value == 0;
        });
    };

    constexpr bae::Reflection::ClassDefaults<WidgetConstexpr> widgetConstexprDefaults;

    constexpr auto emptyIntArrayConstexpr = std::define_static_array(widgetConstexprDefaults.emptyIntArray);
    constexpr auto intArrayConstexpr      = std::define_static_array(widgetConstexprDefaults.IntArray);
    // static constexpr auto floatVectorConstexpr = std::define_static_array(widgetConstexprDefaults.FloatVector);

    static_assert(
        widgetConstexprDefaults.id == 0
        && widgetConstexprDefaults.width == 100
        && widgetConstexprDefaults.height == 50
        && widgetConstexprDefaults.position == glm::vec2(0, 0)
        && isZeroInitialized(emptyIntArrayConstexpr)
        && intArrayConstexpr.size() == 2
        && strlen(widgetConstexprDefaults.characters) == 4
        // && widgetConstexprDefaults.EmptyName == ""
        // && widgetConstexprDefaults.Name == "name"
        && widgetConstexprDefaults.EmptyFloatVector.empty()
        // && floatVectorConstexpr.size() == 5
        && widgetConstexprDefaults.EmptyFloatArray.empty()
        && widgetConstexprDefaults.FloatArray.size() == 10
      , "WidgetConstexprDefault doesn't match class"
    );
    std::println("WidgetConstexprDefault is correct");


    auto widgetDefaults = bae::Reflection::ClassDefaults<Widget>{};
    auto emptyIntArray  = std::span(widgetDefaults.emptyIntArray);
    auto intArray       = std::span(widgetDefaults.IntArray);

    assert(
        widgetDefaults.id == 0
        && widgetDefaults.width == 100
        && widgetDefaults.height == 50
        && widgetDefaults.position == glm::vec2(0, 0)
        && isZeroInitialized(emptyIntArray)
        && intArray.size() == 2
        && strlen(widgetDefaults.characters) == 4
        && widgetDefaults.EmptyName == ""
        && widgetDefaults.Name == "name"
        && widgetDefaults.EmptyFloatVector.empty()
        && widgetDefaults.FloatVector.size() == 5
        && widgetDefaults.EmptyFloatArray.empty()
        && widgetDefaults.FloatArray.size() == 10
        && "WidgetDefault doesn't match class"
    );
    std::println("WidgetDefault is correct");
}
