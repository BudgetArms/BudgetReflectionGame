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
        float PublicDerivedFloat{ 4.f };

    private:
        float PrivateDerivedFloat{ 5.f };

    protected:
        float ProtectedDerivedFloat{ 6.f };
    };


    class DoubleDerived : public Derived
    {
    public:
        float PublicDoubleDerivedFloat{ 7.f };

    private:
        float PrivateDoubleDerivedFloat{ 8.f };

    protected:
        float ProtectedDoubleDerivedFloat{ 9.f };
    };
}
