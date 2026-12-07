#pragma once

#include <cstdint>
#include <string_view>

namespace DragonOS::DragonUI {
enum class AccessibilityRole : uint8_t {
    Unknown,
    Window,        
    Dialog,       
    Pane,        
    Label,  
    Button, 
    TextBox,   
    PasswordBox, 
    CheckBox,  
    RadioButton, 
    ToggleSwitch,
    Menu, 
    MenuBar, 
    MenuItem, 
    Tree, 
    TreeItem,
    List,  
    ListItem,  
    Grid,     
    GridCell,    
    ComboBox,  
    ProgressBar,  
    Slider,   
    ScrollBar,   
    Separator,   
    Image,       
    StatusBar,    
    ToolBar,  
    ToolTip,    
    Hyperlink,   
    Group,      
    Tab,  
    TabItem,  
    TitleBar,   
    Header,     
    Table,     
    TableRow, 
    Notifications,
};

[[nodiscard]] constexpr std::string_view ToString(AccessibilityRole role) noexcept
{
    using R = AccessibilityRole;
    switch (role)
    {
    case R::Window:        return "Window";
    case R::Dialog:        return "Dialog";
    case R::Pane:          return "Pane";
    case R::Label:         return "Label";
    case R::Button:        return "Button";
    case R::TextBox:       return "TextBox";
    case R::PasswordBox:   return "PasswordBox";
    case R::CheckBox:      return "CheckBox";
    case R::RadioButton:   return "RadioButton";
    case R::ToggleSwitch:  return "ToggleSwitch";
    case R::Menu:          return "Menu";
    case R::MenuBar:       return "MenuBar";
    case R::MenuItem:      return "MenuItem";
    case R::Tree:          return "Tree";
    case R::TreeItem:      return "TreeItem";
    case R::List:          return "List";
    case R::ListItem:      return "ListItem";
    case R::Grid:          return "Grid";
    case R::GridCell:      return "GridCell";
    case R::ComboBox:      return "ComboBox";
    case R::ProgressBar:   return "ProgressBar";
    case R::Slider:        return "Slider";
    case R::ScrollBar:     return "ScrollBar";
    case R::Separator:     return "Separator";
    case R::Image:         return "Image";
    case R::StatusBar:     return "StatusBar";
    case R::ToolBar:       return "ToolBar";
    case R::ToolTip:       return "ToolTip";
    case R::Hyperlink:     return "Hyperlink";
    case R::Group:         return "Group";
    case R::Tab:           return "Tab";
    case R::TabItem:       return "TabItem";
    case R::TitleBar:      return "TitleBar";
    case R::Header:        return "Header";
    case R::Table:         return "Table";
    case R::TableRow:      return "TableRow";
    case R::Notifications: return "Notifications";
    case R::Unknown:       break;
    }
    return "Unknown";
}

} 
