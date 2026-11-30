#include "../clipboard/clipboard_manager.h"

/*!
    Preview Selected Theme

    !_method

    ----

    Handles preview selected theme behavior.
*/
void ClipboardManager::previewSelectedTheme()
{
    if (selectedTheme < availableThemes.size())
    {
        config.switchTheme(availableThemes[selectedTheme]);
    }
}
//!

/*!
    Key Theme Cancel

    !_method

    ----

    Handles key theme cancel behavior.
*/
bool ClipboardManager::key_theme_cancel()
{
    if (!config.originalTheme.empty())
    {
        config.switchTheme(config.originalTheme);
    }
    cmd_themeSelectMode = false;
    availableThemes.clear();
    config.originalTheme.clear();
    drawConsole();

    return true;
}
//!

/*!
    Key Theme Apply

    !_method

    ----

    Handles key theme apply behavior.
*/
bool ClipboardManager::key_theme_apply()
{
    if (selectedTheme < availableThemes.size())
    {
        config.switchTheme(availableThemes[selectedTheme]);
        // Save to config
        config.saveConfig();
    }
    cmd_themeSelectMode = false;
    availableThemes.clear();
    config.originalTheme.clear();
    drawConsole();

    return true;
}
//!

/*!
    Key Theme Down

    !_method

    ----

    Handles key theme down behavior.
*/
bool ClipboardManager::key_theme_down()
{
    if (selectedTheme < availableThemes.size() - 1)
    {
        selectedTheme++;
        updateThemeSelectScrollOffset();
        // Apply live preview
        previewSelectedTheme();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Theme Up

    !_method

    ----

    Handles key theme up behavior.
*/
bool ClipboardManager::key_theme_up()
{
    if (selectedTheme > 0)
    {
        selectedTheme--;
        updateThemeSelectScrollOffset();
        // Apply live preview
        previewSelectedTheme();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Theme Top

    !_method

    ----

    Handles key theme top behavior.
*/
bool ClipboardManager::key_theme_top()
{
    selectedTheme = 0;
    themeSelectScrollOffset = 0;
    previewSelectedTheme();
    drawConsole();

    return true;
}
//!

/*!
    Key Theme Bottom

    !_method

    ----

    Handles key theme bottom behavior.
*/
bool ClipboardManager::key_theme_bottom()
{
    if (!availableThemes.empty())
    {
        selectedTheme = availableThemes.size() - 1;
        updateThemeSelectScrollOffset();
        previewSelectedTheme();
        drawConsole();
    }
    return true;
}
//!
