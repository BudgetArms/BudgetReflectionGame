#pragma once


namespace Tests
{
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
}
