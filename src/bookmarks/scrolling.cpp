#include "../clipboard/clipboard_manager.h"
#include "../ui/ui_framework.h"

/*!
    Update Bookmark Scroll Offset

    !_method

    ----

    Keeps the selected bookmark entry visible using the shared dialog layout.
*/
void ClipboardManager::updateScrollOffset()
{
    DialogLayout layout { makeDialogLayout(windowWidth, windowHeight, 600, 500, LINE_HEIGHT, 60, 20, 14) };
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };

    uiEnsureVisible(selectedViewBookmarkGroup, viewBookmarksScrollOffset,
                    entries.size(), layout.visibleItems());
}
//!

/*!
    Update Add Bookmark Scroll Offset

    !_method

    ----

    Keeps the selected add-to-bookmark entry visible using the shared dialog
    layout.
*/
void ClipboardManager::updateAddBookmarkScrollOffset()
{
    DialogLayout layout { makeAddBookmarkLayout(windowWidth, windowHeight, addBookmarkNameMode) };
    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };

    uiEnsureVisible(selectedAddBookmarkGroup, addBookmarkScrollOffset,
                    entries.size(), layout.visibleItems());
}
//!
