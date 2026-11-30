#include "../clipboard/clipboard_manager.h"

/*!
    Key Config Cancel

    !_method

    ----

    Handles key config cancel behavior.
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

    Handles key config select behavior.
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

    Handles key config down behavior.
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

    Handles key config up behavior.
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

    Handles key config top behavior.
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

    Handles key config bottom behavior.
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
