#include <print>

#include "Reflection/Namespaces.hpp"


#include "Enemy.hpp"
#include "Player.hpp"
#include "Reflection/ToString.hpp"


constexpr void ParsingNamespacesExample();

namespace Game {}

int main(int, char*[])
{
    ParsingNamespacesExample();
    return 0;
}


constexpr void ParsingNamespacesExample()
{
    std::println();
    static constexpr auto namespaceData = bae::Reflection::ParseNamespace<^^Game>();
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
