#include "../clipboard/clipboard_manager.h"

/*!
    Key Main Down

    !_method

    ----

    Handles key main down behavior.
*/
bool ClipboardManager::key_main_down()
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
    Key Main Up

    !_method

    ----

    Handles key main up behavior.
*/
bool ClipboardManager::key_main_up()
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
    Key Main Top

    !_method

    ----

    Handles key main top behavior.
*/
bool ClipboardManager::key_main_top()
{
    selectedItem = 0;
    updateConsoleScrollOffset();
    drawConsole();

    return true;
}
//!

/*!
    Key Main Bottom

    !_method

    ----

    Handles key main bottom behavior.
*/
bool ClipboardManager::key_main_bottom()
{
    size_t displayCount = getDisplayItemCount();
    if (displayCount > 0)
    {
        selectedItem = displayCount - 1;
        updateConsoleScrollOffset();
        drawConsole();
    }
    return true;
}
//!
