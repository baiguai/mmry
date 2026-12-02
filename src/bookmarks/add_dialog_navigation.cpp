#include "../clipboard/clipboard_manager.h"

/*!
    Key Addmarks Add

    !_method

    ----

    Adds the currently selected main clip to the selected bookmark group in the
    add-bookmark dialog, avoiding duplicates by decrypted-content comparison,
    then closes/hides as appropriate.
*/
bool ClipboardManager::key_addmarks_add()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    std::string targetPath { addBookmarkCurrentPath };

    if (selectedAddBookmarkGroup < entries.size() && entries[selectedAddBookmarkGroup].isGroup)
    {
        targetPath = entries[selectedAddBookmarkGroup].path;
    }

    if (!items.empty() && selectedItem < getDisplayItemCount())
    {
        size_t actualIndex { getActualItemIndex(selectedItem) };
        std::string clipContent { items[actualIndex].content };
        bool alreadyExists { false };

        for (const auto& line : getBookmarkClipLines(targetPath))
        {
            size_t pos { line.find('|') };
            if (pos == std::string::npos || pos == 0)
            {
                continue;
            }

            std::string encrypted { line.substr(pos + 1) };
            std::string decrypted { encrypted };
            try
            {
                decrypted = decrypt(encrypted, config);
            }
            catch (...)
            {
            }

            if (decrypted == clipContent)
            {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists)
        {
            addClipToBookmarkGroup(targetPath, clipContent);
            std::cout << "Added clip to bookmark group: " << (targetPath.empty() ? "default" : targetPath) << "\n";
        }
        else
        {
            std::cout << "Clip already exists in bookmark group: " << (targetPath.empty() ? "default" : targetPath) << "\n";
        }
    }

    addToBookmarkDialogVisible = false;
    filterAddBookmarksMode = false;
    filterAddBookmarksText.clear();
    drawConsole();
    return true;
}
//!

/*!
    Key Addmarks Down

    !_method

    ----

    Moves selection down in the add-bookmark dialog entry list and updates
    scroll.
*/
bool ClipboardManager::key_addmarks_down()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    if (!entries.empty() && selectedAddBookmarkGroup < entries.size() - 1)
    {
        selectedAddBookmarkGroup++;
        updateAddBookmarkScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Addmarks Up

    !_method

    ----

    Moves selection up in the add-bookmark dialog entry list and updates scroll.
*/
bool ClipboardManager::key_addmarks_up()
{
    if (selectedAddBookmarkGroup > 0)
    {
        selectedAddBookmarkGroup--;
        updateAddBookmarkScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Addmarks Top

    !_method

    ----

    Jumps add-bookmark dialog selection to the first entry and resets scroll.
*/
bool ClipboardManager::key_addmarks_top()
{
    selectedAddBookmarkGroup = 0;
    addBookmarkScrollOffset = 0;
    drawConsole();
    return true;
}
//!

/*!
    Key Addmarks Bottom

    !_method

    ----

    Jumps add-bookmark dialog selection to the last entry and updates scroll.
*/
bool ClipboardManager::key_addmarks_bottom()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    if (!entries.empty())
    {
        selectedAddBookmarkGroup = entries.size() - 1;
        updateAddBookmarkScrollOffset();
        drawConsole();
    }
    return true;
}
//!

/*!
    Key Addmarks Delete

    !_method

    ----

    Deletes the selected bookmark group/clip from the add-bookmark dialog
    context, adjusts selection, and redraws.
*/
bool ClipboardManager::key_addmarks_delete()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    if (selectedAddBookmarkGroup >= entries.size())
    {
        return true;
    }

    const auto& selected { entries[selectedAddBookmarkGroup] };

    if (selected.isGroup)
    {
        deleteBookmarkGroup(selected.path);
        saveBookmarkGroups();
        filterAddBookmarksMode = false;
        filterAddBookmarksText.clear();
    }
    else
    {
        auto lines { getBookmarkClipLines(addBookmarkCurrentPath) };
        for (size_t i = 0; i < lines.size(); ++i)
        {
            size_t pos { lines[i].find('|') };
            if (pos == std::string::npos || pos == 0)
            {
                continue;
            }

            std::string encrypted { lines[i].substr(pos + 1) };
            std::string content { encrypted };
            try
            {
                content = decrypt(encrypted, config);
            }
            catch (...)
            {
            }

            if (content == selected.content)
            {
                lines.erase(lines.begin() + static_cast<long>(i));
                setBookmarkClipLines(addBookmarkCurrentPath, lines);
                break;
            }
        }
    }

    auto remaining { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    if (selectedAddBookmarkGroup >= remaining.size() && !remaining.empty())
    {
        selectedAddBookmarkGroup = remaining.size() - 1;
    }
    if (remaining.empty())
    {
        selectedAddBookmarkGroup = 0;
    }

    updateAddBookmarkScrollOffset();
    drawConsole();
    return true;
}
//!

/*!
    Add Bookmarks Filter Activate

    !_method

    ----

    Enters the only matching group, or leaves filter editing active on the
    filtered list when there is not exactly one group match.
*/
bool ClipboardManager::key_addmarks_filter_activate()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    size_t groupCount { 0 };
    size_t groupIndex { 0 };

    for (size_t i = 0; i < entries.size(); ++i)
    {
        if (entries[i].isGroup)
        {
            groupCount++;
            groupIndex = i;
        }
    }

    filterAddBookmarksMode = false;

    if (groupCount == 1)
    {
        selectedAddBookmarkGroup = groupIndex;
        return key_addmarks_enter_group();
    }

    updateAddBookmarkScrollOffset();
    drawConsole();
    return true;
}
//!

/*!
    Key Addmarks Enter Group

    !_method

    ----

    Descends into the selected group in the add-bookmark dialog, resetting
    selection and scroll for the new path.
*/
bool ClipboardManager::key_addmarks_enter_group()
{
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
    if (selectedAddBookmarkGroup >= entries.size() || !entries[selectedAddBookmarkGroup].isGroup)
    {
        return true;
    }

    addBookmarkCurrentPath = entries[selectedAddBookmarkGroup].path;
    selectedAddBookmarkGroup = 0;
    addBookmarkScrollOffset = 0;
    filterAddBookmarksMode = false;
    filterAddBookmarksText.clear();
    drawConsole();
    return true;
}
//!

/*!
    Key Addmarks Parent Group

    !_method

    ----

    Navigates to the parent group in the add-bookmark dialog, resetting
    selection and scroll.
*/
bool ClipboardManager::key_addmarks_parent_group()
{
    if (addBookmarkCurrentPath.empty())
    {
        return true;
    }

    std::string parentPath { parentGroupPath(addBookmarkCurrentPath) };
    std::string childPath { addBookmarkCurrentPath };
    addBookmarkCurrentPath = parentPath;
    selectedAddBookmarkGroup = 0;
    addBookmarkScrollOffset = 0;
    filterAddBookmarksMode = false;
    filterAddBookmarksText.clear();

    auto entries { getBookmarkEntries(parentPath) };
    for (size_t i = 0; i < entries.size(); ++i)
    {
        if (entries[i].isGroup && entries[i].path == childPath)
        {
            selectedAddBookmarkGroup = i;
            break;
        }
    }

    updateAddBookmarkScrollOffset();
    drawConsole();
    return true;
}
//!
