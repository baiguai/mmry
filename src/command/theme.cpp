#include "../clipboard/clipboard_manager.h"

/*!
    Preview Selected Theme

    !_method

    ----

    Applies the currently highlighted theme immediately for live preview without
    persisting it to config.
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

    Cancels theme selection by restoring the original theme, clearing theme
    picker state, and redrawing.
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

    Applies the selected theme, saves config to persist it, exits theme picker
    mode, and redraws.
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

    Moves theme selection down, updates scroll, applies live preview, and
    redraws.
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

    Moves theme selection up, updates scroll, applies live preview, and redraws.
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

    Jumps theme selection to the first theme, resets scroll, previews it, and
    redraws.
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

    Jumps theme selection to the last theme, updates scroll, previews it, and
    redraws.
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
