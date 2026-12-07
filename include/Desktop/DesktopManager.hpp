

#pragma once

#include <WindowManager/WindowManager.hpp>
#include <Desktop/DesktopScene.hpp>

#include <memory>

namespace DragonOS::Graphics { class Renderer; }

namespace DragonOS::Desktop {


class DesktopManager final {
public:
    DesktopManager() noexcept = default;
    ~DesktopManager() noexcept;

    DesktopManager(const DesktopManager&)            = delete;
    DesktopManager& operator=(const DesktopManager&) = delete;
    DesktopManager(DesktopManager&&)                 = delete;
    DesktopManager& operator=(DesktopManager&&)      = delete;

    [[nodiscard]] bool Initialize() noexcept;

    void Shutdown() noexcept;


    void Render(
        Graphics::Renderer& renderer,
        float               width,
        float               height) noexcept;

    void Resize(float width, float height) noexcept;

    void Update(float deltaTime) noexcept;

    [[nodiscard]] DesktopScene& GetScene() noexcept { return *m_pScene; }

    [[nodiscard]] WindowManager::WindowManager& GetWindowManager() noexcept
    {
        return *m_pWindowManager;
    }

private:
    std::unique_ptr<DesktopScene>              m_pScene;
    std::unique_ptr<WindowManager::WindowManager> m_pWindowManager;
    bool                                       m_initialized{ false };
};

} 
