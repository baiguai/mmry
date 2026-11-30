#include "../clipboard/clipboard_manager.h"
#include "../ui/ui_framework.h"

/*!
    Update Edit Dialog Scroll Offset

    !_method

    ----

    Handles update edit dialog scroll offset behavior.
*/
void ClipboardManager::updateEditDialogScrollOffset()
{
    DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 400);
    const int lineHeight = 15;
    const int charWidth = 8;
    int maxCharsPerLine = (dims.width - 50) / charWidth;
    if (maxCharsPerLine < 1) maxCharsPerLine = 1;

    // Calculate the visual line number of the cursor
    int cursorVisualLine = 0;
    std::istringstream iss(editDialogInput);
    std::string logicalLine;
    for (int i = 0; i < (int)editDialogCursorLine; ++i)
    {
        if (!std::getline(iss, logicalLine)) break;
        if (logicalLine.empty())
        {
            cursorVisualLine++;
        }
        else
        {
            cursorVisualLine += (logicalLine.length() + maxCharsPerLine - 1) / maxCharsPerLine;
        }
    }
    // Add visual lines from the current logical line, up to the cursor
    cursorVisualLine += editDialogCursorPos / maxCharsPerLine;

    // Calculate max visible lines
    int maxVisibleLines = (dims.height - 70 - 15) / lineHeight; // 70 for header/footer, 15 for some padding
    if (maxVisibleLines < 1) maxVisibleLines = 1;

    // Adjust scroll offset
    if (cursorVisualLine < editDialogScrollOffset)
    {
        editDialogScrollOffset = cursorVisualLine;
    }
    else if (cursorVisualLine >= editDialogScrollOffset + maxVisibleLines)
    {
        editDialogScrollOffset = cursorVisualLine - maxVisibleLines + 1;
    }

    // Clamp scroll offset
    if (editDialogScrollOffset < 0)
    {
        editDialogScrollOffset = 0;
    }
}
//!

/*!
    Update Console Scroll Offset

    !_method

    ----

    Keeps the selected clipboard item visible using shared scroll helpers.
*/
void ClipboardManager::updateConsoleScrollOffset()
{
    const int SCROLL_INDICATOR_HEIGHT { 15 };
    int startY { (filterMode || commandMode || cmd_themeSelectMode || cmd_configSelectMode) ? 45 : 20 };
    int availableHeight { windowHeight - startY - 10 };
    size_t displayCount { getDisplayItemCount() };

    size_t visibleItems { uiVisibleItems(availableHeight, LINE_HEIGHT) };
    if (displayCount > visibleItems)
    {
        visibleItems = uiVisibleItems(availableHeight - SCROLL_INDICATOR_HEIGHT, LINE_HEIGHT);
    }
    if (visibleItems > 1)
    {
        visibleItems++;
    }

    uiEnsureVisible(selectedItem, consoleScrollOffset, displayCount, visibleItems);
}
//!

/*!
    Update Pinned Scroll Offset

    !_method

    ----

    Handles update pinned scroll offset behavior.
*/
void ClipboardManager::updatePinnedScrollOffset()
{
    if (selectedViewPinnedItem < viewPinnedScrollOffset)
    {
        viewPinnedScrollOffset = selectedViewPinnedItem;
    }
    else if (selectedViewPinnedItem >= viewPinnedScrollOffset + m_maxVisiblePinnedItems)
    {
        viewPinnedScrollOffset = selectedViewPinnedItem - m_maxVisiblePinnedItems + 1;
    }
}
//!

/*!
    Update Theme Select Scroll Offset

    !_method

    ----

    Keeps the selected theme visible using shared scroll helpers.
*/
void ClipboardManager::updateThemeSelectScrollOffset()
{
    uiEnsureVisible(selectedTheme, themeSelectScrollOffset, availableThemes.size(), 10);
}
//!

/*!
    Update Config Select Scroll Offset

    !_method

    ----

    Keeps the selected config option visible using shared scroll helpers.
*/
void ClipboardManager::updateConfigSelectScrollOffset()
{
    uiEnsureVisible(selectedConfig, configSelectScrollOffset, availableConfigs.size(), 10);
}
//!

/*!
    Update Help Dialog Scroll Offset

    !_method

    ----

    Handles update help dialog scroll offset behavior.
*/
void ClipboardManager::updateHelpDialogScrollOffset(int direction)
{
    const int STEP = 15;

    // Positive direction scrolls down (reveals content below).
    helpDialogScrollOffset += direction * STEP;

    DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 500);
    const int visibleHeight = dims.height - HELP_CONTENT_TOP_OFFSET;
    const int contentHeight = measureHelpContentHeight(HELP_LINE_HEIGHT, HELP_GAP);
    const int maxScroll = std::max(0, contentHeight - visibleHeight);

    if (helpDialogScrollOffset < 0)
    {
        helpDialogScrollOffset = 0;
    }
    else if (helpDialogScrollOffset > maxScroll)
    {
        helpDialogScrollOffset = maxScroll;
    }
}
//!
