#pragma once


namespace Tests
{
    class WidgetConstexpr
    {
    public:
        constexpr WidgetConstexpr(int& id_) : id(id_) {}

    private:
        int id;
        int width  = 100;
        int height = 50;
        glm::vec2 position{};    // if uninitialized => ClassDefault has error highlighting
        int emptyIntArray[10]{}; // if uninitialized => ClassDefault has error highlighting
        int IntArray[2]{ 4, 3 };
        char characters[5]{ "char" };
        std::string EmptyName;
        std::string Name{ "name" };
        std::vector<float> EmptyFloatVector;
        std::vector<float> FloatVector{ 1, 2, 3, 4, 5 }; // ClassDefault => converted to std::span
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
