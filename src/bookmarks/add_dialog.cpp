#include "../clipboard/clipboard_manager.h"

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

    Appends a typed character to the new group name field. Path and registry
    separators are ignored so nested names cannot corrupt group storage.
*/
bool ClipboardManager::key_addmarks_name_add_char(char c)
{
    if (c != '/' && c != '|' && c != '\r' && c != '\n')
    {
        addBookmarkNameInput += c;
        drawConsole();
    }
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

    Creates a child group under the currently open group (unless one with that
    name already exists), selects it in the dialog and hides the field.
*/
bool ClipboardManager::key_addmarks_create_group()
{
    if (addBookmarkNameInput.empty())
    {
        return true;
    }

    std::string fullPath { joinGroupPath(addBookmarkCurrentPath, addBookmarkNameInput) };
    bool groupExists { false };
    for (const auto& group : bookmarkGroups)
    {
        if (group == fullPath)
        {
            groupExists = true;
            break;
        }
    }

    if (!groupExists)
    {
        bookmarkGroups.push_back(fullPath);
        saveBookmarkGroups();
    }

    filterAddBookmarksMode = false;
    filterAddBookmarksText.clear();

    auto entries { getBookmarkEntries(addBookmarkCurrentPath) };
    selectedAddBookmarkGroup = 0;
    for (size_t i = 0; i < entries.size(); ++i)
    {
        if (entries[i].isGroup && entries[i].path == fullPath)
        {
            selectedAddBookmarkGroup = i;
            break;
        }
    }

    addBookmarkScrollOffset = 0;
    updateAddBookmarkScrollOffset();
    addBookmarkNameMode = false;
    addBookmarkNameInput.clear();
    std::cout << "DBG created=" << fullPath << " entries=" << getBookmarkEntries(addBookmarkCurrentPath).size()
              << " selected=" << selectedAddBookmarkGroup << " scroll=" << addBookmarkScrollOffset
              << " filter='" << filterAddBookmarksText << "'\n";
    drawConsole();
    return true;
}
//!
