#ifndef UI_FRAMEWORK_H
#define UI_FRAMEWORK_H

#include "../ui.h"

#include <cstddef>
#include <string>
#include <vector>

struct DialogLayout
{
    DialogDimensions dims;
    int lineHeight;
    int listTop;
    int footerHeight;
    int visibleItemLimit;

    int listHeight() const;
    size_t visibleItems() const;
    int maxContentChars(int reservedChars = 0) const;
};

DialogLayout makeDialogLayout(int windowWidth, int windowHeight, int preferredWidth, int preferredHeight,
                              int lineHeight = 18, int listTop = 60, int footerHeight = 20,
                              int visibleItemLimit = 0);

DialogLayout makeAddBookmarkLayout(int windowWidth, int windowHeight, bool nameMode);

struct DialogViewData
{
    std::string title;
    std::vector<std::string> headerLines;
    size_t highlightedHeaderLine { std::string::npos };
    std::vector<std::string> items;
    size_t selectedItem { 0 };
    size_t scrollOffset { 0 };
    std::string footer;
    std::string emptyMessage;
};

struct DialogViewStyle
{
    unsigned long bgColor;
    unsigned long textColor;
    unsigned long selColor;
    unsigned long borderColor;
};

struct ScrollRange
{
    size_t start;
    size_t end;
};

size_t uiVisibleItems(int availableHeight, int lineHeight);
ScrollRange uiVisibleRange(size_t itemCount, size_t scrollOffset, size_t visibleItems);
void uiEnsureVisible(size_t& selectedItem, size_t& scrollOffset, size_t itemCount, size_t visibleItems);

std::string uiFitText(const std::string& text, int maxChars);
std::vector<std::string> uiFitLines(const std::vector<std::string>& lines, int maxChars);

#ifdef __linux__
void uiDrawDialog(Display* display, Window window, GC gc, XFontStruct* font,
                  const DialogLayout& layout, const DialogViewData& view, const DialogViewStyle& style);
#endif

#ifdef _WIN32
void uiDrawDialog(HDC hdc, const DialogLayout& layout, const DialogViewData& view,
                  const DialogViewStyle& style, int winSelRectHeight, int winSelRectOffsetY);
#endif

#endif
