// VLD include
#if _DEBUG && __has_include(<vld.h>)
#include <vld.h>
#endif

// STD includes
#include <chrono>
// used for std::terminate
#include <exception>
#include <filesystem>
#include <memory>
#include <print>
#include <meta>


// External libraries includes
#if _WIN32
#include <Windows.h>
#endif

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#ifdef STEAMWORKS_ENABLED
#pragma warning (push)
#pragma warning (disable: 4996)
#include <steam_api.h>
#pragma warning (pop)
#endif


// Engine includes
#include "Components/FpsCounterComponent.hpp"
#include "Components/TextComponent.hpp"
#include "Core/BudgetEngine.hpp"
#include "Core/GameObject.hpp"
#include "Core/Logger.hpp"
#include "Core/Renderer.hpp"
#include "Core/Scene.hpp"
#include "Reflection/ClassDefaults.hpp"
#include "Managers/ResourceManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Wrappers/Texture2D.hpp"


#ifndef __EMSCRIPTEN__
#include "Sounds/MixerSoundSystem.hpp"
#endif

#ifdef STEAMWORKS_ENABLED
#include "Core/Achievement.hpp"
#include "Managers/AchievementManager.hpp"
#include "Managers/SteamManager.hpp"
#endif


// Game Includes


namespace fs = std::filesystem;

static void Start();

[[maybe_unused]] static void LoadFpsCounterScene();
[[maybe_unused]] static void LoadGameNameScene();
[[maybe_unused]] static void Start();

class TestingClass
{
public:
    float m_PublicFloat{};

private:
    float m_PrivateFloat{};
};
const std::string g_GameName = "Reflection Property Examples";

int main(int, char*[])
{
    // to fix const std::chrono::zoned_time* (fake) leaks
    #if _DEBUG && __has_include(<vld.h>)
    VLDDisable();
    (void)std::chrono::current_zone();
    VLDEnable();
    #endif

    bae::Logger::Initialize(g_GameName, bae::LogVerbosity::Normal);

    #if _DEBUG && __has_include(<vld.h>)
    bae::Logger::LogSuccess("VLD is enabled");
    #else
    bae::Logger::LogNormal("VLD is disabled");
    #endif

    std::println();


    bae::Utils::Window window{ g_GameName, "./Resources/", 992, 450, false };

    bae::GameObject::m_bDebugCreation    = false;
    bae::GameObject::m_bDebugDestruction = false;

    #if __EMSCRIPTEN__
    window.ResourceFolder = "";
    #else

    if(!fs::exists(window.ResourceFolder))
    {
        bae::Logger::LogWarning("Existing ResourceFolder not found, changing resource folder");
        window.ResourceFolder = "../Resources/";
    }

    if(!fs::exists(window.ResourceFolder))
    {
        bae::Logger::LogFatal("Resources Folder Not Found");
        std::terminate();
    }

    #ifdef STEAMWORKS_ENABLED
    bae::SteamManager::GetInstance().Initialize();
    #endif

    #endif

    bae::Logger::DebugPrintAllColors();
    bae::Logger::DebugPrintAllVerbosity();

    int interger                                 = 10;
    constexpr std::meta::info intergerReflection = ^^interger;
    std::println(R"(Testing Reflection: Name "{}", Value "{}")", std::meta::display_string_of(intergerReflection),
                 [:intergerReflection:]);

    class TestingClass
    {
    public:
        int publicInt{ 5 };

        int GetPrivateInt() const { return privateInt; };
        void SetPrivateInt(int integer) { privateInt = integer; };

    private:
        int privateInt{ 10 };
    };


    TestingClass testingClass{};
    testingClass.publicInt = 20;

    auto defaultTestingClass = bae::Reflection::ClassDefaults<TestingClass>();

    std::println("Before {} {} Default Change: {}", std::meta::identifier_of(^^defaultTestingClass),
                 std::meta::identifier_of(^^TestingClass::publicInt), defaultTestingClass.Defaults.publicInt);
    bae::Reflection::ClassDefaults<TestingClass>::Defaults.publicInt = 650.0f;
    std::println("After {} {} Default Change: {}", std::meta::identifier_of(^^defaultTestingClass),
                 std::meta::identifier_of(^^TestingClass::publicInt), defaultTestingClass.Defaults.publicInt);
    std::println();

    std::println("Before {} {} reset: {}", std::meta::identifier_of(^^testingClass),
                 std::meta::identifier_of(^^TestingClass::publicInt), testingClass.publicInt);
    testingClass.publicInt = defaultTestingClass.Defaults.publicInt;
    std::println("After {} {} reset: {}", std::meta::identifier_of(^^testingClass),
                 std::meta::identifier_of(^^TestingClass::publicInt), testingClass.publicInt);


    TestingClass testingClassPrivate{};
    testingClassPrivate.SetPrivateInt(3);

    std::println("Before {} {} reset: {}", std::meta::identifier_of(^^testingClassPrivate),
                 "privateInt", testingClassPrivate.GetPrivateInt());
    testingClassPrivate.SetPrivateInt(defaultTestingClass.Defaults.privateInt);
    std::println("After {} {} reset: {}", std::meta::identifier_of(^^testingClassPrivate),
                 "privateInt", testingClassPrivate.GetPrivateInt());


    bae::BudgetEngine engine(window);
    engine.Run(Start);


    #ifdef STEAMWORKS_ENABLED
    bae::SteamManager::GetInstance().Shutdown();
    #endif

    std::println();
    std::println();
    return 0;
}


void Start()
{
    LoadFpsCounterScene();
    LoadGameNameScene();
}

void LoadFpsCounterScene()
{
    auto& fpsScene = bae::SceneManager::GetInstance().CreateScene("FpsCounterScene");

    auto fontSmall = bae::ResourceManager::GetInstance().LoadFont("Fonts/Lingua.otf", 18);

    auto fpsCounter = std::make_unique<bae::GameObject>("Fps Counter");
    fpsCounter->AddComponent<bae::FpsTextComponent>(*fpsCounter, fontSmall, bae::Color::White);

    const bae::WindowSize windowSize = bae::Renderer::GetInstance().GetSDLWindowSize();

    fpsCounter->SetWorldLocation({ windowSize.Width, 0.f });
    fpsCounter->AddLocation({ -75.f, 5.f });

    fpsScene.Add(std::move(fpsCounter));
}

void LoadGameNameScene()
{
    auto& gameNameScene = bae::SceneManager::GetInstance().CreateScene("Game Name Scene");
    auto font           = bae::ResourceManager::GetInstance().LoadFont("Fonts/Lingua.otf", 48);

    auto gameName = std::make_unique<bae::GameObject>("Game Name");
    gameName->AddComponent<bae::TextComponent>(*gameName, g_GameName, font, bae::Color::Green);

    gameNameScene.Add(std::move(gameName));
}
