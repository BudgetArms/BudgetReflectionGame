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
        float PublicDoubleDerivedFloat{ 4.f };

    private:
        float PrivateDoubleDerivedFloat{ 5.f };

    protected:
        float ProtectedDoubleDerivedFloat{ 6.f };
    };
}
