#include "../clipboard/clipboard_manager.h"

/*!
    Key Help Hide

    !_method

    ----

    Handles key help hide behavior.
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

    Handles key help scroll down behavior.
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

    Handles key help scroll up behavior.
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

    Handles key help scroll top behavior.
*/
bool ClipboardManager::key_help_scroll_top()
{
    helpDialogScrollOffset = 0;
    drawConsole();
    return true;
}
//!
