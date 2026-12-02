#include "../clipboard/clipboard_manager.h"

/*!
    Key Help Hide

    !_method

    ----

    Closes the help dialog and redraws the console.
*/
bool ClipboardManager::key_help_hide()
{
    helpDialogVisible = false;
    drawConsole();
    return true;
}
//!

/*!
    Key Help Scroll Down

    !_method

    ----

    Scrolls help content downward by one step via
    `updateHelpDialogScrollOffset(1)` and redraws.
*/
bool ClipboardManager::key_help_scroll_down()
{
    updateHelpDialogScrollOffset(1);
    drawConsole();
    return true;
}
//!

/*!
    Key Help Scroll Up

    !_method

    ----

    Scrolls help content upward by one step via
    `updateHelpDialogScrollOffset(-1)` and redraws.
*/
bool ClipboardManager::key_help_scroll_up()
{
    updateHelpDialogScrollOffset(-1);
    drawConsole();
    return true;
}
//!

/*!
    Key Help Scroll Top

    !_method

    ----

    Resets help dialog scroll offset to the top and redraws.
*/
bool ClipboardManager::key_help_scroll_top()
{
    helpDialogScrollOffset = 0;
    drawConsole();
    return true;
}
//!
