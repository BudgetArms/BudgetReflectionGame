#pragma once

#include <meta>
#include <print>

#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"
#include "Reflection/Clamp.hpp"
#include "Reflection/Namespaces.hpp"
#include "Reflection/ToString.hpp"
#include "Reflection/TypeInfo.hpp"


namespace Tests
{
    template<std::meta::info Namespace, bool bRecursiveNamespaceSearch>
        requires bae::Reflection::TemplateArgumentMustBeNamespace<Namespace>
    constexpr void PrintParsedNamespace();

    template<std::meta::info MemberVariable>
        requires bae::Reflection::IsDataMember<MemberVariable>
    constexpr void PrintParsedClamp();
}


template<std::meta::info Namespace, bool bRecursiveNamespaceSearch>
    requires bae::Reflection::TemplateArgumentMustBeNamespace<Namespace>
constexpr void Tests::PrintParsedNamespace()
{
    std::println();
    static constexpr auto namespaceData = bae::Reflection::ParseNamespace<Namespace, bRecursiveNamespaceSearch>();
    template for(constexpr bae::Reflection::ClassData classData : namespaceData)
    {
        constexpr auto className                      = classData.Name;
        constexpr bae::Reflection::Access classAccess = classData.Access;
        std::println("Class {:<5} | Access {}",
                     className,
                     bae::Reflection::EnumToString(classAccess)
        );

        static constexpr auto classMembers = classData.GetMembers();
        template for(constexpr bae::Reflection::ClassMemberData classMember : classMembers)
        {
            constexpr auto classMemberName                          = classMember.Name;
            constexpr bae::Reflection::Access classMemberAccess     = classMember.Access;
            constexpr bae::Reflection::Category classMemberCategory = classMember.Category;

            std::println("\tVariable: {:<20}  |  Access {:<10}  |  Category {}",
                         classMemberName,
                         bae::Reflection::EnumToString(classMemberAccess),
                         classMemberCategory.Name
            );
        }
    }
    std::println();
}


template<std::meta::info MemberVariable>
    requires bae::Reflection::IsDataMember<MemberVariable>
constexpr void Tests::PrintParsedClamp()
{
    using reflectedType = bae::Reflection::ReflectedType<MemberVariable>;

    std::optional<bae::Reflection::Clamp<reflectedType>> clampOpt
            = bae::Reflection::ParseClamp<MemberVariable>();

    if(!clampOpt.has_value())
    {
        return;
    }

    bae::Reflection::Clamp<reflectedType> clampResult = clampOpt.value();

    reflectedType min = clampResult.Min;
    reflectedType max = clampResult.Max;
    std::println("{:<20} Clamp Range: [{}, {}]", std::meta::identifier_of(MemberVariable), min, max);
}
