#include <algorithm>
#include <array>
#include <meta>
#include <print>
#include <vector>

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Reflection/ClassDefaults.hpp"

#include "Tests/Widget.hpp"


constexpr void ClassDefaultsWidgetExample();

int main(int, char*[])
{
    ClassDefaultsWidgetExample();
    return 0;
}

constexpr bool IsArrayZeroInitialized(const auto& array)
{
    return std::ranges::all_of(array, [](const auto& value) constexpr
    {
        return value == 0;
    });
};

constexpr void ClassDefaultsWidgetExample()
{
    /*
     * this works and compiles, but due int* pointer not being default initialized
     * and the ClassDefaults implementation, it mentions 
     * "Local variable widgetDefaults did not evaluate to a constant: uninitialized value"
     * but it still compiles, but show squiggly error lines under 'widgetDefaults'
    */


    // making it static fixed the std::string errors
    static constexpr bae::Reflection::ClassDefaults<Tests::WidgetConstexpr> widgetConstexprDefaults;

    constexpr auto emptyIntArrayConstexpr          = std::define_static_array(widgetConstexprDefaults.emptyIntArray);
    constexpr auto intArrayConstexpr               = std::define_static_array(widgetConstexprDefaults.IntArray);
    static constexpr auto charactersArrayConstexpr = std::define_static_array(widgetConstexprDefaults.characters);
    static constexpr auto floatVectorConstexpr     = std::define_static_array(widgetConstexprDefaults.FloatVector);

    static_assert(
        widgetConstexprDefaults.id == 0
        && widgetConstexprDefaults.width == 100
        && widgetConstexprDefaults.height == 50
        && widgetConstexprDefaults.position == glm::vec2(0, 0)
        && IsArrayZeroInitialized(emptyIntArrayConstexpr)
        && intArrayConstexpr.size() == 2
        && charactersArrayConstexpr.size() == 5
        && widgetConstexprDefaults.EmptyName == ""
        && widgetConstexprDefaults.Name == "name"
        && widgetConstexprDefaults.EmptyFloatVector.empty()
        && floatVectorConstexpr.size() == 5
        && widgetConstexprDefaults.EmptyFloatArray.empty()
        && widgetConstexprDefaults.FloatArray.size() == 10
      , "WidgetConstexprDefault doesn't match class"
    );
    std::println("WidgetConstexprDefault is correct");


    bae::Reflection::ClassDefaults<Tests::Widget> widgetDefaults;
    [[maybe_unused]] auto emptyIntArray = std::span(widgetDefaults.emptyIntArray);
    [[maybe_unused]] auto intArray      = std::span(widgetDefaults.IntArray);

    assert(
        widgetDefaults.id == 0
        && widgetDefaults.width == 100
        && widgetDefaults.height == 50
        && widgetDefaults.position == glm::vec2(0, 0)
        && IsArrayZeroInitialized(emptyIntArray)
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
