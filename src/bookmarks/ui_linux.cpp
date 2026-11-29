#include "../ui.h"
#include <sstream>

#ifdef __linux__

/*!
    Draw Add To Bookmark Dialog

    !_method

    ----

    Draws the Bookmark Group dialog, including the optional new group name
    field used by the 'a' key binding.
*/
void drawAddToBookmarkDialog(
    Display* display, Window window, GC gc, XFontStruct* font,
    const DialogDimensions& dims,
    const std::string& currentPath,
    const std::vector<std::string>& displayedGroups,
    size_t selectedGroup, size_t scrollOffset,
    bool filterMode, bool filterEditing, const std::string& filterText,
    bool nameMode, const std::string& nameInput,
    unsigned long bgColor, unsigned long textColor,
    unsigned long selColor, unsigned long borderColor)
{
    XSetForeground(display, gc, bgColor);
    XFillRectangle(display, window, gc, dims.x, dims.y, dims.width, dims.height);
    XSetForeground(display, gc, borderColor);
    XDrawRectangle(display, window, gc, dims.x, dims.y, dims.width, dims.height);

    std::string title = "Bookmark Group";
    int titleWidth = XTextWidth(font, title.c_str(), title.length());
    XDrawString(display, window, gc, dims.x + (dims.width - titleWidth) / 2, dims.y + 25, title.c_str(), title.length());

    XSetForeground(display, gc, textColor);
    std::string pathDisplay = "Path: /" + (currentPath.empty() ? "" : currentPath);
    XDrawString(display, window, gc, dims.x + 20, dims.y + 42, pathDisplay.c_str(), pathDisplay.length());

    int y = dims.y + 60;
    int visibleItems = 9;

    if (nameMode)
    {
        XDrawString(display, window, gc, dims.x + 20, dims.y + 72, "New group name:", 16);

        XSetForeground(display, gc, selColor);
        XFillRectangle(display, window, gc, dims.x + 20, dims.y + 82, dims.width - 40, 25);
        XSetForeground(display, gc, textColor);
        XDrawRectangle(display, window, gc, dims.x + 20, dims.y + 82, dims.width - 40, 25);

        std::string displayInput = nameInput + "_";
        XDrawString(display, window, gc, dims.x + 25, dims.y + 99, displayInput.c_str(), displayInput.length());

        XSetForeground(display, gc, textColor);
        XDrawString(display, window, gc, dims.x + 20, dims.y + 132, "Groups and clips:", 17);

        y = dims.y + 152;
        visibleItems = 5;
    }

    size_t startIdx = scrollOffset;
    size_t endIdx = std::min(startIdx + static_cast<size_t>(visibleItems), displayedGroups.size());

    for (size_t i = startIdx; i < endIdx; ++i)
    {
        std::string displayText { displayedGroups[i] };
        if (i == selectedGroup)
        {
            displayText = "> " + displayText;
            XSetForeground(display, gc, selColor);
            XFillRectangle(display, window, gc, dims.x + 15, y - 12, dims.width - 30, 15);
            XSetForeground(display, gc, textColor);
        }
        XDrawString(display, window, gc, dims.x + 20, y, displayText.c_str(), displayText.length());
        y += 18;
    }

    if (filterMode)
    {
        std::string filterDisplay = "Filter: /" + filterText + (filterEditing ? "_" : "");
        XDrawString(display, window, gc, dims.x + 20, dims.y + dims.height - 20, filterDisplay.c_str(), filterDisplay.length());
    }
}
//!

void drawViewBookmarksDialog(
    Display* display, Window window, GC gc, XFontStruct* font,
    const DialogDimensions& dims,
    const std::string& title,
    const std::vector<std::string>& items,
    size_t selectedItem, size_t scrollOffset,
    bool filterActive, const std::string& filterText,
    int itemLineHeight,
    const std::string& emptyMessage,
    unsigned long bgColor, unsigned long textColor,
    unsigned long selColor, unsigned long borderColor)
{
    XSetForeground(display, gc, bgColor);
    XFillRectangle(display, window, gc, dims.x, dims.y, dims.width, dims.height);
    XSetForeground(display, gc, borderColor);
    XDrawRectangle(display, window, gc, dims.x, dims.y, dims.width, dims.height);

    int titleWidth = XTextWidth(font, title.c_str(), title.length());
    XDrawString(display, window, gc, dims.x + (dims.width - titleWidth) / 2, dims.y + 25, title.c_str(), title.length());

    XSetForeground(display, gc, textColor);
    int y = dims.y + 60;

    if (items.empty() && !emptyMessage.empty())
    {
        XDrawString(display, window, gc, dims.x + 20, y, emptyMessage.c_str(), emptyMessage.length());
    }
    else
    {
        const int VISIBLE_ITEMS = 15;
        size_t startIdx = scrollOffset;
        size_t endIdx = std::min(startIdx + static_cast<size_t>(VISIBLE_ITEMS), items.size());

        for (size_t i = startIdx; i < endIdx; ++i)
        {
            std::string displayText { items[i] };

            if (i == selectedItem)
            {
                displayText = "> " + displayText;
                XSetForeground(display, gc, selColor);
                XFillRectangle(display, window, gc, dims.x + 15, y - 12, dims.width - 30, 15);
                XSetForeground(display, gc, textColor);
            }

            XDrawString(display, window, gc, dims.x + 20, y, displayText.c_str(), displayText.length());
            y += itemLineHeight;
        }
    }

    if (filterActive)
    {
        std::string filterDisplay = "Filter: /" + filterText + "_";
        XDrawString(display, window, gc, dims.x + 20, dims.y + dims.height - 20, filterDisplay.c_str(), filterDisplay.length());
    }
}

#endif
