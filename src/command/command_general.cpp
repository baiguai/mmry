#include "../clipboard/clipboard_manager.h"

/*!
    Key Command Execute

    !_method

    ----

    Handles key command execute behavior.
*/
bool ClipboardManager::key_command_execute()
{
    if (!commandText.empty())
    {
        executeCommand(commandText);
    }
    commandMode = false;
    commandText = "";
    drawConsole();
    return true;
}
//!

/*!
    Key Command Down

    !_method

    ----

    Handles key command down behavior.
*/
bool ClipboardManager::key_command_down()
{
    size_t displayCount = getDisplayItemCount();
    if (selectedItem < displayCount - 1)
    {
        selectedItem++;
        updateConsoleScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Command Up

    !_method

    ----

    Handles key command up behavior.
*/
bool ClipboardManager::key_command_up()
{
    if (selectedItem > 0)
    {
        selectedItem--;
        updateConsoleScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Command Detect

    !_method

    ----

    Handles key command detect behavior.
*/
bool ClipboardManager::key_command_detect()
{
    if (commandText == "theme")
    {
        // Enter theme selection mode
        commandMode = false;
        cmd_themeSelectMode = true;
        availableThemes = config.discoverThemes();
        // Store original theme and apply first theme for preview
        if (!availableThemes.empty())
        {
            config.originalTheme = config.theme;
            selectedTheme = 0;
            config.switchTheme(availableThemes[0]);
        }
        drawConsole();
        return true;
    }
    if (commandText == "config")
    {
        // Enter config selection mode
        commandMode = false;
        cmd_configSelectMode = true;
        availableConfigs = config.discoverConfigs();
        drawConsole();
        return true;
    }

    // Add space to command text for other commands
    commandText += " ";
    drawConsole();

    return true;
}
//!
