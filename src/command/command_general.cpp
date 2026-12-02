#include "../clipboard/clipboard_manager.h"

/*!
    Key Command Execute

    !_method

    ----

    Executes the current command buffer when non-empty, exits command mode,
    clears the command text, and redraws the console.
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

    Moves selection down in the background clip list while command mode is
    active, keeping scroll offset in sync and redrawing.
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

    Moves selection up in the background clip list while command mode is active,
    updates scroll offset, and redraws.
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

    Handles Space in command mode as a command dispatcher shortcut. `theme`
    enters theme picker with live preview, `config` enters config picker; other
    commands get a trailing space appended for argument entry.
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
