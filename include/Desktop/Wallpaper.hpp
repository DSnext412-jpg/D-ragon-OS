
#pragma once

#include <Graphics/Color.hpp>

#include <cstdint>
#include <d2d1.h>

namespace DragonOS::Graphics { class Renderer; }
namespace DragonOS::Theme   { class ThemeManager; }

namespace DragonOS::Desktop {

enum class WallpaperType : uint8_t {
    SolidColor,   
    Gradient,   
};

class Wallpaper final {
public:
    Wallpaper() noexcept = default;
    ~Wallpaper() noexcept;

    Wallpaper(const Wallpaper&)            = delete;
    Wallpaper& operator=(const Wallpaper&) = delete;
    Wallpaper(Wallpaper&&)                 = delete;
    Wallpaper& operator=(Wallpaper&&)      = delete;

   
    void Render(
        Graphics::Renderer& renderer,
        float               width,
        float               height) noexcept;

    void Resize(float width, float height) noexcept;

    void SetSolidColor(const Graphics::Color& color) noexcept;

    void SetGradient(
        const Graphics::Color& top,
        const Graphics::Color& bottom) noexcept;

    void SetThemeManager(const Theme::ThemeManager& themeManager) noexcept;

private:
    void ReleaseResources() noexcept;
    void CreateGradientResources(Graphics::Renderer& renderer) noexcept;


    WallpaperType     m_type{ WallpaperType::Gradient };

    Graphics::Color   m_solidColor{ 7.0f / 255.0f, 10.0f / 255.0f, 18.0f / 255.0f };
    Graphics::Color   m_gradientTop{ 20.0f / 255.0f, 24.0f / 255.0f, 34.0f / 255.0f };
    Graphics::Color   m_gradientBottom{ 7.0f / 255.0f, 10.0f / 255.0f, 18.0f / 255.0f };

    ID2D1LinearGradientBrush* m_pGradientBrush{ nullptr };

    const Theme::ThemeManager* m_pThemeManager{ nullptr };

    float               m_width{ 0.0f };
    float               m_height{ 0.0f };
    std::uint32_t       m_lastTargetGeneration{ 0 };
};

} 
