#include <algorithm>
#include <array>
#include <meta>
#include <print>
#include <vector>

#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "Reflection/ClassDefaults.hpp"

#include "Tests/ClassInheritance.hpp"
#include "Tests/Widget.hpp"


constexpr void ClassDefaultsWidgetExample();
constexpr void ClassDefaultsInheritanceExample();
constexpr void ClassDefaultsDoubleInheritanceExample();

int main(int, char*[])
{
    ClassDefaultsWidgetExample();
    ClassDefaultsInheritanceExample();
    ClassDefaultsDoubleInheritanceExample();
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
    // todo: update this text below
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
      , "Widget ConstexprDefault doesn't match class"
    );
    std::println("Widget ConstexprDefault is correct");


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
        && "Widget Default doesn't match class"
    );
    std::println("Widget Default is correct");
}

constexpr void ClassDefaultsInheritanceExample()
{
    static constexpr bae::Reflection::ClassDefaults<Tests::Base> baseConstexprDefaults;

    static_assert(
        baseConstexprDefaults.PublicBaseFloat == 1.f
        && baseConstexprDefaults.PrivateBaseFloat == 2.f
        && baseConstexprDefaults.ProtectedBaseFloat == 3.f

      , "base ConstexprDefault doesn't match class"
    );
    std::println("base ConstexprDefault is correct");


    static constexpr bae::Reflection::ClassDefaults<Tests::Derived> derivedConstexprDefaults;

    static_assert(
        derivedConstexprDefaults.PublicBaseFloat == 1.f
        && derivedConstexprDefaults.PrivateBaseFloat == 2.f
        && derivedConstexprDefaults.ProtectedBaseFloat == 3.f

        && derivedConstexprDefaults.PublicDerivedFloat == -1.f
        && derivedConstexprDefaults.PrivateDerivedFloat == -2.f
        && derivedConstexprDefaults.ProtectedDerivedFloat == -3.f

      , "derived ConstexprDefault doesn't match class"
    );
    std::println("derived ConstexprDefault is correct");


    static constexpr bae::Reflection::ClassDefaults<Tests::Derived, false> derivedNoBaseConstexprDefaults;

    static_assert(
        derivedNoBaseConstexprDefaults.PublicDerivedFloat == -1.f
        && derivedNoBaseConstexprDefaults.PrivateDerivedFloat == -2.f
        && derivedNoBaseConstexprDefaults.ProtectedDerivedFloat == -3.f

      , "derivedNoBase ConstexprDefault doesn't match class"
    );
    std::println("derivedNoBase ConstexprDefault is correct");
}

constexpr void ClassDefaultsDoubleInheritanceExample()
{
    static constexpr bae::Reflection::ClassDefaults<Tests::DoubleDerived> doubleDerivedConstexprDefaults;

    static_assert(
        doubleDerivedConstexprDefaults.PublicBaseFloat == 1.f
        && doubleDerivedConstexprDefaults.PrivateBaseFloat == 2.f
        && doubleDerivedConstexprDefaults.ProtectedBaseFloat == 3.f

        && doubleDerivedConstexprDefaults.PublicDerivedFloat == -1.f
        && doubleDerivedConstexprDefaults.PrivateDerivedFloat == -2.f
        && doubleDerivedConstexprDefaults.ProtectedDerivedFloat == -3.f

        && doubleDerivedConstexprDefaults.PublicDoubleDerivedFloat == 4.f
        && doubleDerivedConstexprDefaults.PrivateDoubleDerivedFloat == 5.f
        && doubleDerivedConstexprDefaults.ProtectedDoubleDerivedFloat == 6.f

      , "DoubleDerived ConstexprDefault doesn't match class"
    );
    std::println("DoubleDerived ConstexprDefault is correct");


    static constexpr bae::Reflection::ClassDefaults<Tests::DoubleDerived, false> doubleDerivedNoBaseConstexprDefaults;

    static_assert(
        doubleDerivedNoBaseConstexprDefaults.PublicDoubleDerivedFloat == 4.f
        && doubleDerivedNoBaseConstexprDefaults.PrivateDoubleDerivedFloat == 5.f
        && doubleDerivedNoBaseConstexprDefaults.ProtectedDoubleDerivedFloat == 6.f

      , "DoubleDerivedNoBase ConstexprDefault doesn't match class"
    );
    std::println("DoubleDerivedNoBase ConstexprDefault is correct");
}
