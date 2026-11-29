#include "../clipboard_manager.h"

/*!
    Add Marks Name Start

    !_method

    ----

    Shows the new group name field in the Bookmark Group dialog, clearing any
    text left over from a previous entry.
*/
bool ClipboardManager::key_addmarks_name_start()
{
    addBookmarkNameMode = true;
    addBookmarkNameInput.clear();
    drawConsole();
    return true;
}
//!

/*!
    Add Marks Name Add Char

    !_method

    ----

    Appends a typed character to the new group name field.
*/
bool ClipboardManager::key_addmarks_name_add_char(char c)
{
    addBookmarkNameInput += c;
    drawConsole();
    return true;
}
//!

/*!
    Add Marks Name Back

    !_method

    ----

    Removes the last character from the new group name field.
*/
bool ClipboardManager::key_addmarks_name_back()
{
    if (!addBookmarkNameInput.empty())
    {
        addBookmarkNameInput.pop_back();
        drawConsole();
    }
    return true;
}
//!

/*!
    Add Marks Name Hide

    !_method

    ----

    Hides the new group name field without creating a group, leaving the
    Bookmark Group dialog open.
*/
bool ClipboardManager::key_addmarks_name_hide()
{
    addBookmarkNameMode = false;
    addBookmarkNameInput.clear();
    drawConsole();
    return true;
}
//!

/*!
    Add Marks Create Group

    !_method

    ----

    Creates a bookmark group from the name field (unless one with that name
    already exists), selects it in the dialog and hides the field.
*/
bool ClipboardManager::key_addmarks_create_group()
{
    if (addBookmarkNameInput.empty())
    {
        return true;
    }

    bool groupExists = false;
    for (size_t i = 0; i < bookmarkGroups.size(); ++i)
    {
        if (bookmarkGroups[i] == addBookmarkNameInput)
        {
            groupExists = true;
            selectedAddBookmarkGroup = i;
            break;
        }
    }

    if (!groupExists)
    {
        bookmarkGroups.push_back(addBookmarkNameInput);
        selectedAddBookmarkGroup = bookmarkGroups.size() - 1;
        saveBookmarkGroups();
    }

    updateAddBookmarkScrollOffset();
    addBookmarkNameMode = false;
    addBookmarkNameInput.clear();
    drawConsole();
    return true;
}
//!
