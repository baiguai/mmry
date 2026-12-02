#include "../clipboard/clipboard_manager.h"

/*!
    Key Config Cancel

    !_method

    ----

    Exits config selection mode and returns to command mode with an empty
    command buffer, clearing config picker state and redrawing.
*/
bool ClipboardManager::key_config_cancel()
{
    cmd_configSelectMode = false;
    commandMode = true;
    commandText = "";
    availableConfigs.clear();
    selectedItem = 0;
    drawConsole();
    return true;
}
//!

/*!
    Key Config Select

    !_method

    ----

    Confirms the selected config key by pre-filling command mode with
    `config <key> <currentValue>`, allowing the user to edit and submit the new
    value.
*/
bool ClipboardManager::key_config_select()
{
    if (selectedConfig < availableConfigs.size())
    {
        std::string configKey = availableConfigs[selectedConfig];
        std::string currentValue = config.getConfigValue(configKey);
        cmd_configSelectMode = false;
        commandText = "config " + configKey + " " + currentValue;
        commandMode = true;
        availableConfigs.clear();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Config Down

    !_method

    ----

    Moves config picker selection down, updates scroll offset, and redraws.
*/
bool ClipboardManager::key_config_down()
{
    if (selectedConfig < availableConfigs.size() - 1)
    {
        selectedConfig++;
        updateConfigSelectScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Config Up

    !_method

    ----

    Moves config picker selection up, updates scroll offset, and redraws.
*/
bool ClipboardManager::key_config_up()
{
    if (selectedConfig > 0)
    {
        selectedConfig--;
        updateConfigSelectScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Config Top

    !_method

    ----

    Jumps config picker selection to the first entry and resets scroll offset.
*/
bool ClipboardManager::key_config_top()
{
    selectedConfig = 0;
    configSelectScrollOffset = 0;
    drawConsole();
    return true;
}
//!

/*!
    Key Config Bottom

    !_method

    ----

    Jumps config picker selection to the last entry, updates scroll offset, and
    redraws.
*/
bool ClipboardManager::key_config_bottom()
{
    if (!availableConfigs.empty())
    {
        selectedConfig = availableConfigs.size() - 1;
        updateConfigSelectScrollOffset();
        drawConsole();
    }
    return true;
}
//!
