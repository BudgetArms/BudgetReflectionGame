#pragma once


namespace Tests
{
    class Base
    {
    public:
        float PublicBaseFloat{ 1.f };

    private:
        float PrivateBaseFloat{ 2.f };

    protected:
        float ProtectedBaseFloat{ 3.f };
    };

    class Derived : public Base
    {
    public:
        float PublicDerivedFloat{ -1.f };

    private:
        float PrivateDerivedFloat{ -2.f };

    protected:
        float ProtectedDerivedFloat{ -3.f };
    };


    class DoubleDerived : public Derived
    {
    public:
        float PublicDerivedFloat{ -1.f };

    private:
        float PrivateDerivedFloat{ -2.f };

    protected:
        float ProtectedDerivedFloat{ -3.f };
    };
}
