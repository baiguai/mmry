#include "../clipboard/clipboard_manager.h"

/*!
    Global Escape

    !_method

    ----

    Closes the innermost active input or dialog, or hides the window when no
    dialog is open. The new group name field and bookmark filters close before
    their parent dialog.
*/
bool ClipboardManager::key_global_escape()
{
    if (editDialogVisible)
    {
        if (key_edit_escape()) return true;
    }
    if (addBookmarkNameMode)
    {
        if (key_addmarks_name_hide()) return true;
    }
    if (filterBookmarksMode)
    {
        filterBookmarksMode = false;
        filterBookmarksText.clear();
        drawConsole();
        return true;
    }
    if (filterAddBookmarksMode || !filterAddBookmarksText.empty())
    {
        filterAddBookmarksMode = false;
        filterAddBookmarksText.clear();
        updateAddBookmarkScrollOffset();
        drawConsole();
        return true;
    }
    if (pinnedDialogVisible)
    {
        pinnedDialogVisible = false;
        drawConsole();
    }
    else if (addToBookmarkDialogVisible)
    {
        // Escape hides dialog but not window
        addToBookmarkDialogVisible = false;
        drawConsole();
    }
    else if (helpDialogVisible)
    {
        // Escape hides help dialog but not window
        if (helpFilterMode)
        {
            helpFilterMode = false;
            helpFilterText.clear();
            helpDialogScrollOffset = 0;
            drawConsole();
            return true;
        }
        helpDialogVisible = false;
        helpDialogScrollOffset = 0;
        drawConsole();
    }
    else if (viewBookmarksDialogVisible)
    {
        // Escape hides view bookmarks dialog but not window
        viewBookmarksDialogVisible = false;
        drawConsole();
    }
    else if (filterMode)
    {
        // Escape exits filter mode but doesn't hide window
        filterMode = false;
        filterText = "";
        filteredItems.clear();
        selectedItem = 0;
        drawConsole();
    }
    else if (commandMode)
    {
        // Escape exits command mode but doesn't hide window
        commandMode = false;
        commandText = "";
        selectedItem = 0;
        drawConsole();
    }
    else if (cmd_themeSelectMode)
    {
        // Restore original theme and exit theme selection mode but doesn't hide window
        if (!config.originalTheme.empty())
        {
            config.switchTheme(config.originalTheme);
        }
        cmd_themeSelectMode = false;
        availableThemes.clear();
        config.originalTheme.clear();
        selectedItem = 0;
        drawConsole();
    }
    else if (cmd_configSelectMode)
    {
        // Exit config selection mode and return to command mode
        cmd_configSelectMode = false;
        commandMode = true;
        commandText = "";
        availableConfigs.clear();
        selectedItem = 0;
        drawConsole();
    }
    else
    {
        // Normal escape behavior - hide window
        hideWindow();
    }

    return true;
}
//!

/*!
    Key Edit Escape

    !_method

    ----

    Closes the edit dialog without saving changes and redraws the console.
*/
bool ClipboardManager::key_edit_escape()
{
    editDialogVisible = false;
    drawConsole();
    return true;
}
//!
