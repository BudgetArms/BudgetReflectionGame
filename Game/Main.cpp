// VLD include
#if !NDEBUG && __has_include(<vld.h>)
#include <vld.h>
#endif

// STD includes
#include <chrono>
// used for std::terminate
#include <exception>
#include <filesystem>
#include <print>
#include <memory>


// External libraries includes
#if _WIN32
#include <Windows.h>
#endif

#include <imgui.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>


#ifdef STEAMWORKS_ENABLED

#ifdef _MSC_VER
#pragma warning (push)
#pragma warning (disable: 4996)
#endif

#include <steam_api.h>

#ifdef _MSC_VER
#pragma warning (pop)
#endif

#endif


// Engine includes
#include "Components/FpsCounterComponent.hpp"
#include "Components/TextComponent.hpp"
#include "Core/BudgetEngine.hpp"
#include "Core/GameObject.hpp"
#include "Core/Logger.hpp"
#include "Core/Renderer.hpp"
#include "Core/Scene.hpp"
#include "Editor/Editor.hpp"
#include "Managers/ResourceManager.hpp"
#include "Managers/SceneManager.hpp"
#include "Singletons/GameTime.hpp"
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
#include "Base/TestFunctions.hpp"
#include "Components/EnemyComponent.hpp"
#include "Components/PlayerComponent.hpp"


namespace fs = std::filesystem;


[[maybe_unused]] static void LoadFpsCounterScene();
[[maybe_unused]] static void LoadGameNameScene();
[[maybe_unused]] static void Start();


const std::string g_GameName = "Reflection Property Examples";

int main(int, char*[])
{
    // to fix const std::chrono::zoned_time* (fake) leaks
    #if !NDEBUG && __has_include(<vld.h>)
    VLDDisable();
    (void)std::chrono::current_zone();
    VLDEnable();
    #endif

    bae::Logger::Initialize(g_GameName, bae::LogVerbosity::Normal);

    #if !NDEBUG && __has_include(<vld.h>)
    bae::Logger::LogSuccess("VLD is enabled");
    #else
    bae::Logger::LogNormal("VLD is disabled");
    #endif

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

    bae::BudgetEngine engine(window);
    engine.Run(Start);


    #ifdef STEAMWORKS_ENABLED
    bae::SteamManager::GetInstance().Shutdown();
    #endif

    return 0;
}


void Start()
{
    LoadFpsCounterScene();
    LoadGameNameScene();

    auto& editor = bae::Editor::GetInstance();
    editor.Init();

    editor.AddWindow("FPS Window", bae::DockSlot::Floating, []()
    {
        ImGui::SetWindowPos(ImVec2(0, 360), ImGuiCond_FirstUseEver);

        const std::string text = std::format("FPS: {:.0f}", bae::GameTime::GetInstance().GetFPS());
        ImGui::Text(text.c_str(), text.size());
    });

    Tests::PrintParsedNamespace<^^Game, true>();


    // static std::optional<std::size_t> selected;
    static bae::Component* selectedComponent{};

    editor.AddWindow("Inspector", bae::DockSlot::Right, []()
    {
        std::vector<bae::GameObject*> gameObjects{};

        const std::vector<std::shared_ptr<bae::Scene>>& scenes = bae::SceneManager::GetInstance().GetScenes();
        for(const std::shared_ptr<bae::Scene>& scene : scenes)
        {
            gameObjects.append_range(scene->GetObjects());
        }


        ImGui::Text("GameObjects:");

        for(bae::GameObject* gameObject : gameObjects)
        {
            if(!gameObject)
            {
                continue;
            }

            // GameObject are expandable, but not selectable
            if(ImGui::TreeNodeEx(
                gameObject,
                ImGuiTreeNodeFlags_SpanAvailWidth |
                ImGuiTreeNodeFlags_OpenOnArrow,
                "%s",
                gameObject->GetName().c_str()))
            {
                auto& components = gameObject->GetComponents();

                for(const std::unique_ptr<bae::Component>& component : components)
                {
                    if(!component)
                    {
                        continue;
                    }

                    const std::string name = typeid(*component).name();
                    bool isSelected        = selectedComponent == component.get();
                    if(ImGui::Selectable(name.data(), isSelected))
                    {
                        selectedComponent = component.get();
                    }
                }

                ImGui::TreePop();
            }
        }
    });

    editor.AddWindow("Details", bae::DockSlot::Right, []()
    {
        // Property Field
        {
            static float value                = 10.f;
            constexpr float defaultFloatValue = 1.f;
            ImGui::Text("Float Value");
            ImGui::SameLine();

            ImGui::SetNextItemWidth(100.0f);
            ImGui::DragFloat("##FloatValue", &value, 0.5f, 0.f, 0.f, "%.1f");

            if(value != defaultFloatValue)
            {
                ImGui::SameLine();
                if(ImGui::Button("Reset"))
                {
                    value = defaultFloatValue;
                }
            }
        }

        if(!selectedComponent)
        {
            ImGui::TextUnformatted("Nothing selected");
            return;
        }

        const std::string componentText = std::format("{}", typeid(*selectedComponent).name());
        ImGui::Text(componentText.c_str());
        ImGui::SameLine();

        ImGui::SetNextItemWidth(50.0f);
        static int value = 5;
        ImGui::DragInt("##Item", &value);
    });
}

void LoadFpsCounterScene()
{
    auto& fpsScene = bae::SceneManager::GetInstance().CreateScene("FpsCounterScene");

    auto fontSmall = bae::ResourceManager::GetInstance().LoadFont("Fonts/Lingua.otf", 18);

    auto fpsCounter = std::make_unique<bae::GameObject>("Fps Counter");
    fpsCounter->AddComponent<bae::FpsTextComponent>(*fpsCounter, fontSmall, bae::Color::White);

    const bae::WindowSize windowSize = bae::Renderer::GetInstance().GetSDLWindowSize();

    fpsCounter->SetWorldLocation({ 0.f, windowSize.Height });
    fpsCounter->AddLocation({ 10.f, -25.f });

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
