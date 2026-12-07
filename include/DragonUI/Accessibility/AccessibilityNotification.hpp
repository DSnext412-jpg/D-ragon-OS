#pragma once

#include <DragonUI/Accessibility/AccessibilityRole.hpp>
#include <DragonUI/Accessibility/AccessibilityState.hpp>

#include <functional>
#include <string_view>
#include <vector>

namespace DragonOS::DragonUI {

class Element;


enum class AccessibilityEvent : uint8_t {
    None,
    FocusChanged,  
    NameChanged,     
    HelpChanged,      
    ValueChanged,    
    LiveRegionChanged,
    SelectionChanged,
    Show,          
    Hide,          
    StructuredChanged,
    Alert,          
    Invoked,       
    Toggled,        
    Expanded,       
    Collapsed,       
    AutomationIdChanged, 
};

[[nodiscard]] constexpr std::string_view ToString(AccessibilityEvent evt) noexcept
{
    using E = AccessibilityEvent;
    switch (evt)
    {
    case E::FocusChanged:       return "FocusChanged";
    case E::NameChanged:        return "NameChanged";
    case E::HelpChanged:        return "HelpChanged";
    case E::ValueChanged:       return "ValueChanged";
    case E::PropertyChanged:    return "PropertyChanged";
    case E::LiveRegionChanged:  return "LiveRegionChanged";
    case E::SelectionChanged:   return "SelectionChanged";
    case E::Show:               return "Show";
    case E::Hide:               return "Hide";
    case E::StructuredChanged:  return "StructuredChanged";
    case E::Alert:              return "Alert";
    case E::Invoked:            return "Invoked";
    case E::Toggled:            return "Toggled";
    case E::Expanded:           return "Expanded";
    case E::Collapsed:          return "Collapsed";
    case E::AutomationIdChanged:return "AutomationIdChanged";
    case E::None:               break;
    }
    return "None";
}

struct AccessibilityEventArgs {
    AccessibilityEvent type{ AccessibilityEvent::None };
    Element*           element{};
    AccessibilityRole  role{ AccessibilityRole::Unknown };
    AccessibilityState state{ AccessibilityState::None };
    std::wstring_view  name;
    std::wstring_view  value;
};


class AccessibilityNotificationHub final {
public:
    using Listener = std::function<void(const AccessibilityEventArgs&)>;

    AccessibilityNotificationHub() noexcept = default;
    ~AccessibilityNotificationHub() noexcept { Clear(); }

    AccessibilityNotificationHub(const AccessibilityNotificationHub&) = delete;
    AccessibilityNotificationHub& operator=(const AccessibilityNotificationHub&) = delete;

    class Subscription final {
    public:
        Subscription() = default;
        Subscription(const Subscription&) = delete;
        Subscription& operator=(const Subscription&) = delete;
        Subscription(Subscription&& other) noexcept { *this = std::move(other); }

        Subscription& operator=(Subscription&& other) noexcept
        {
            if (this != &other)
            {
                Release();
                m_hub = other.m_hub;
                m_id = other.m_id;
                other.m_id = 0;
            }
            return *this;
        }

        ~Subscription() { Release(); }

        [[nodiscard]] explicit operator bool() const noexcept { return m_id != 0; }
        void Detach() noexcept { Release(); }

    private:
        friend class AccessibilityNotificationHub;
        Subscription(AccessibilityNotificationHub* hub, uint64_t id) noexcept
            : m_hub(hub), m_id(id) {}

        void Release() noexcept
        {
            if (m_hub && m_id != 0)
                m_hub->Remove(m_id);
            m_id = 0;
        }

        AccessibilityNotificationHub* m_hub{};
        uint64_t m_id{};
    };

    Subscription Subscribe(Listener listener) noexcept;
    void Publish(const AccessibilityEventArgs& args) noexcept;

    void Notify(AccessibilityEvent type, Element* element,
                std::wstring_view name = {}, std::wstring_view value = {}) noexcept;

    void Clear() noexcept { m_listeners.clear(); m_nextId = 1; }

private:
    struct Entry { uint64_t id{}; Listener listener; };
    void Remove(uint64_t id) noexcept;

    std::vector<Entry> m_listeners;
    uint64_t m_nextId{ 1 };
};

} // namespace DragonOS::DragonUI
