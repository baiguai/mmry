#include "../clipboard/clipboard_manager.h"

/*!
    Key Main Down

    !_method

    ----

    Moves the main-list selection down by one item when possible, updates the
    console scroll offset to keep it visible, and redraws.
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

    Moves the main-list selection up by one item when possible, updates the
    console scroll offset, and redraws.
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

    Jumps main-list selection to the first item, resets scroll positioning via
    `updateConsoleScrollOffset`, and redraws.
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

    Jumps main-list selection to the last visible/display item when present,
    updates scroll offset, and redraws.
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
