

#pragma once

#include <memory>

namespace DragonOS::Graphics { class Renderer; }
namespace DragonOS::Desktop { class Desktop; }

namespace DragonOS::Desktop {


class DesktopScene final {
public:
    DesktopScene();
    ~DesktopScene() noexcept;

    DesktopScene(const DesktopScene&)            = delete;
    DesktopScene& operator=(const DesktopScene&) = delete;
    DesktopScene(DesktopScene&&)                 = delete;
    DesktopScene& operator=(DesktopScene&&)      = delete;

    void Render(
        Graphics::Renderer& renderer,
        float               width,
        float               height) noexcept;

    void Resize(float width, float height) noexcept;

    void Update(float deltaTime) noexcept;

    [[nodiscard]] Desktop& GetDesktop() noexcept { return *m_pDesktop; }

private:
    std::unique_ptr<Desktop> m_pDesktop;
};

} // namespace DragonOS::Desktop
