
#pragma once

#include <memory>

namespace DragonOS::Graphics { class Renderer; }
namespace DragonOS::Desktop { class Wallpaper; }

namespace DragonOS::Desktop {

class Desktop final {
public:
    Desktop();
    ~Desktop() noexcept;

    Desktop(const Desktop&)            = delete;
    Desktop& operator=(const Desktop&) = delete;
    Desktop(Desktop&&)                 = delete;
    Desktop& operator=(Desktop&&)      = delete;

    void Render(
        Graphics::Renderer& renderer,
        float               width,
        float               height) noexcept;

    void Resize(float width, float height) noexcept;

    void AddIcon() {}

    void RemoveIcon() {}

    void SetWallpaper() {}

    [[nodiscard]] Wallpaper& GetWallpaper() noexcept { return *m_pWallpaper; }

private:
    std::unique_ptr<Wallpaper> m_pWallpaper;
};

} // namespace DragonOS::Desktop
