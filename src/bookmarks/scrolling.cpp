#include "../clipboard_manager.h"

void ClipboardManager::updateScrollOffset()
{
    DialogDimensions dims { calculateDialogDimensions(windowWidth, windowHeight, 600, 500) };
    const int ITEM_LINE_HEIGHT { 25 };
    const int LIST_START_OFFSET_Y { 60 };

    int availableHeight { dims.contentHeight - LIST_START_OFFSET_Y };
    int dynamicVisibleItems { std::max(1, availableHeight / ITEM_LINE_HEIGHT) };

    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    size_t currentItemCount { entries.size() };

    if (selectedViewBookmarkGroup < viewBookmarksScrollOffset)
    {
        viewBookmarksScrollOffset = selectedViewBookmarkGroup;
    }
    else if (selectedViewBookmarkGroup >= viewBookmarksScrollOffset + static_cast<size_t>(dynamicVisibleItems))
    {
        viewBookmarksScrollOffset = selectedViewBookmarkGroup - static_cast<size_t>(dynamicVisibleItems) + 1;
    }

    if (currentItemCount == 0)
    {
        viewBookmarksScrollOffset = 0;
    }
    else if (viewBookmarksScrollOffset + static_cast<size_t>(dynamicVisibleItems) > currentItemCount)
    {
        viewBookmarksScrollOffset = static_cast<size_t>(std::max(0, static_cast<int>(currentItemCount) - dynamicVisibleItems));
    }
}

void ClipboardManager::updateAddBookmarkScrollOffset()
{
    const int VISIBLE_ITEMS { 9 };

    auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksMode ? filterAddBookmarksText : "") };
    size_t currentItemCount { entries.size() };

    if (selectedAddBookmarkGroup < addBookmarkScrollOffset)
    {
        addBookmarkScrollOffset = selectedAddBookmarkGroup;
    }
    else if (selectedAddBookmarkGroup >= addBookmarkScrollOffset + static_cast<size_t>(VISIBLE_ITEMS))
    {
        addBookmarkScrollOffset = selectedAddBookmarkGroup - static_cast<size_t>(VISIBLE_ITEMS) + 1;
    }

    if (currentItemCount == 0)
    {
        addBookmarkScrollOffset = 0;
    }
    else if (addBookmarkScrollOffset + static_cast<size_t>(VISIBLE_ITEMS) > currentItemCount)
    {
        addBookmarkScrollOffset = static_cast<size_t>(std::max(0, static_cast<int>(currentItemCount) - VISIBLE_ITEMS));
    }
}
