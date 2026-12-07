
#pragma once

#include <Windows.h>
#include <cstdint>
#include <memory>

#include <Engine/Engine.hpp>
#include <Window/Window.hpp>

#ifdef _DEBUG
#define APP_LOG(msg)  ::OutputDebugStringW(L"[DragonOS] " msg L"\n")
#define APP_LOGF(...)                                                         \
    do {                                                                      \
        wchar_t _buf[512];                                                    \
        ::swprintf_s(_buf, __VA_ARGS__);                                      \
        ::OutputDebugStringW(L"[DragonOS] ");                                 \
        ::OutputDebugStringW(_buf);                                           \
        ::OutputDebugStringW(L"\n");                                          \
    } while (false)
#else
#define APP_LOG(msg)  ((void)0)
#define APP_LOGF(...) ((void)0)
#endif

namespace DragonOS::Core {

class Application final {
public:
    Application() = default;
    ~Application() noexcept;

    Application(const Application&)            = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&)                 = delete;
    Application& operator=(Application&&)      = delete;


    [[nodiscard]] bool Initialize(
        HINSTANCE hInstance,
        int       nCmdShow) noexcept;


    [[nodiscard]] int Run() noexcept;

 
    void Shutdown() noexcept;

private:
    std::unique_ptr<DragonOS::Window::Window> m_pWindow;
    std::unique_ptr<DragonOS::Engine::Engine> m_pEngine;

    bool   m_isRunning{ false };

    LARGE_INTEGER m_perfFreq{};
    LARGE_INTEGER m_prevTime{};
};

} 
