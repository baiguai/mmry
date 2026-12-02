#include "../clipboard/clipboard_manager.h"

/*!
    Update Window Dimensions

    !_method

    ----

    Applies a new window size, enforcing Linux minimums, updating cached width/
    height in both runtime and config, then recalculating clip-list width and
    console scroll position.
*/
void ClipboardManager::updateWindowDimensions(int newWidth, int newHeight)
{

#ifdef __linux__
    // Enforce minimum window size constraints
    if (newWidth < MIN_WINDOW_WIDTH)
    {
        newWidth = MIN_WINDOW_WIDTH;
    }
    if (newHeight < MIN_WINDOW_HEIGHT)
    {
        newHeight = MIN_WINDOW_HEIGHT;
    }
#endif
    
    
    // if (debugging) logfile << "updateWindowDimensions (internal): newWidth=" << newWidth << ", newHeight=" << newHeight << " -> windowWidth=" << windowWidth << ", windowHeight=" << windowHeight << std::endl;
    windowWidth = newWidth;
    windowHeight = newHeight;
    config.windowWidth = windowWidth;
    config.windowHeight = windowHeight;
    updateClipListWidth();
    updateConsoleScrollOffset();
}
//!

/*!
    Update Clip List Width

    !_method

    ----

    Computes the usable clip-list width from window width minus horizontal
    margins, clamping to a 200px minimum for readability on small windows.
*/
void ClipboardManager::updateClipListWidth()
{
    // Calculate clip list width with margins (10px on each side)
    clipListWidth = windowWidth - 20;
    
    // Ensure minimum width for usability
    if (clipListWidth < 200)
    {
        clipListWidth = 200;
    }
}
//!
