// VLD include
#include "Reflection/Category.hpp"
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


    class TestingClass
    {
    public:
        int publicInt{ 5 };
        [[=bae::Reflection::Category{ "cool" }]] float publicFloat{ 5 };
        [[=1]] [[=12]] std::string_view publicString{ "Reflection World!" };

        // [[=bae::Reflection::Category("Hello")]] [[=bae::Reflection::Category("World")]]
        [[=bae::Reflection::Category("Hello")]]
        std::string_view publicStringDouble{ "Reflection World Double!" };

        [[=bae::Reflection::Category("shit-?\\-")]] std::string_view publicSpecialSymbols{ "Special Symbols" };

        int GetPrivateInt() const { return privateInt; };
        void SetPrivateInt(int integer) { privateInt = integer; };

    private:
        int privateInt{ 10 };
    };

    std::println();

    // constexpr auto PrintCategoryData = [&](std::meta::info variableInfo)
    // {
    //     constexpr std::string_view categoryFloat = bae::Reflection::ParseCategory<variableInfo>();
    //     // Substitution failed with Reflection = <empty>
    //     std::println("{} Category: {}", std::meta::identifier_of(variableInfo), categoryFloat);
    // };


    constexpr std::meta::info variableReflectionFloat = ^^TestingClass::publicFloat;
    constexpr std::string_view categoryFloat          = bae::Reflection::ParseCategory<variableReflectionFloat>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionFloat), categoryFloat);

    //*
    constexpr std::meta::info variableReflectionInt = ^^TestingClass::publicInt;
    constexpr std::string_view categoryInt          = bae::Reflection::ParseCategory<variableReflectionInt>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionInt), categoryInt);

    constexpr std::meta::info variableReflectionString = ^^TestingClass::publicString;
    constexpr std::string_view categoryString          = bae::Reflection::ParseCategory<variableReflectionString>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionString), categoryString);

    constexpr std::meta::info variableReflectionStringDouble = ^^TestingClass::publicStringDouble;
    constexpr std::string_view categoryStringDouble = bae::Reflection::ParseCategory<variableReflectionStringDouble>();
    std::println("{} Category: {}", std::meta::identifier_of(variableReflectionStringDouble), categoryStringDouble);
    //*/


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
