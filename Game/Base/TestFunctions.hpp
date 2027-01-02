#pragma once

#include <meta>
#include <print>

#include "Reflection/Access.hpp"
#include "Reflection/Category.hpp"
#include "Reflection/Namespaces.hpp"
#include "Reflection/ToString.hpp"


namespace Tests
{
    template<std::meta::info Namespace, bool bRecursiveNamespaceSearch>
        requires bae::Reflection::TemplateArgumentMustBeNamespace<Namespace>
    constexpr void PrintParsedNamespace();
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
