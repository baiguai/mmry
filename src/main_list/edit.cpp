#include "../clipboard/clipboard_manager.h"

/*!
    Key Main Edit Start

    !_method

    ----

    Handles key main edit start behavior.
*/
bool ClipboardManager::key_main_edit_start()
{
    if (!items.empty() && selectedItem < getDisplayItemCount())
    {
        size_t actualIndex = getActualItemIndex(selectedItem);
        editDialogInput = items[actualIndex].content;
        editDialogVisible = true;
        editDialogScrollOffset = 0;

        // Initialize cursor position
        editDialogCursorLine = 0;
        editDialogCursorPos = 0;
        std::string lastLine;
        for (char c : editDialogInput)
        {
            if (c == '\n')
            {
                editDialogCursorLine++;
                lastLine.clear();
            }
            else
            {
                lastLine += c;
            }
        }
        editDialogCursorPos = lastLine.length();

        updateEditDialogScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Edit Cursor Left

    !_method

    ----

    Handles key edit cursor left behavior.
*/
bool ClipboardManager::key_edit_cursor_left()
{
    if (editDialogCursorPos > 0)
    {
        editDialogCursorPos--;
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Edit Cursor Right

    !_method

    ----

    Handles key edit cursor right behavior.
*/
bool ClipboardManager::key_edit_cursor_right()
{
    std::string currentLine = "";
    std::istringstream iss(editDialogInput);
    for (size_t i = 0; i <= editDialogCursorLine; ++i)
    {
        std::getline(iss, currentLine);
    }

    if (editDialogCursorPos < currentLine.length())
    {
        editDialogCursorPos++;
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Edit Cursor Up

    !_method

    ----

    Handles key edit cursor up behavior.
*/
bool ClipboardManager::key_edit_cursor_up()
{
    if (editDialogCursorLine > 0)
    {
        editDialogCursorLine--;
        std::string currentLine = "";
        std::istringstream iss(editDialogInput);
        for (size_t i = 0; i <= editDialogCursorLine; ++i)
        {
            std::getline(iss, currentLine);
        }
        if (editDialogCursorPos > currentLine.length())
        {
            editDialogCursorPos = currentLine.length();
        }
        updateEditDialogScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Edit Cursor Down

    !_method

    ----

    Handles key edit cursor down behavior.
*/
bool ClipboardManager::key_edit_cursor_down()
{
    size_t totalLines = 1;
    for (char c : editDialogInput)
    {
        if (c == '\n') totalLines++;
    }
    if (editDialogCursorLine < totalLines - 1)
    {
        editDialogCursorLine++;
        std::string currentLine = "";
        std::istringstream iss(editDialogInput);
        for (size_t i = 0; i <= editDialogCursorLine; ++i)
        {
            std::getline(iss, currentLine);
        }
        if (editDialogCursorPos > currentLine.length())
        {
            editDialogCursorPos = currentLine.length();
        }
        updateEditDialogScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Edit Home

    !_method

    ----

    Handles key edit home behavior.
*/
bool ClipboardManager::key_edit_home()
{
    editDialogCursorPos = 0;
    updateEditDialogScrollOffset();
    drawConsole();
    return true;
}
//!

/*!
    Key Edit End

    !_method

    ----

    Handles key edit end behavior.
*/
bool ClipboardManager::key_edit_end()
{
    std::string currentLine = "";
    std::istringstream iss(editDialogInput);
    for (size_t i = 0; i <= editDialogCursorLine; ++i)
    {
        std::getline(iss, currentLine);
    }
    editDialogCursorPos = currentLine.length();
    updateEditDialogScrollOffset();
    drawConsole();
    return true;
}
//!
