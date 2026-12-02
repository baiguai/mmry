#include "../clipboard/clipboard_manager.h"

/*!
    Key Main Edit Start

    !_method

    ----

    Opens the edit dialog for the selected clip, copies its content into the
    edit buffer, resets scroll, places the cursor at the end of the last line,
    and redraws.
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

    Moves the edit cursor one character left within the current line when not
    already at column 0, then redraws.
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

    Moves the edit cursor one character right, bounded by the current logical
    line length, then redraws.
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

    Moves the edit cursor to the previous logical line, clamps column to that
    line's length, updates scroll offset, and redraws.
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

    Moves the edit cursor to the next logical line, clamps column to that
    line's length, updates scroll offset, and redraws.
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

    Moves the edit cursor to column 0 on the current line, updates scroll, and
    redraws.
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

    Moves the edit cursor to the end of the current logical line, updates
    scroll offset, and redraws.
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
