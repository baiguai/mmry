#include "ui_framework.h"
#include "../utils/utils.h"

/*!
    Dialog Layout

    !_method

    ----

    Returns the vertical space available to dialog list rows below the header
    and above the footer.
*/
int DialogLayout::listHeight() const
{
    return std::max(1, dims.contentHeight - listTop - footerHeight);
}
//!

/*!
    Dialog Visible Items

    !_method

    ----

    Returns the number of list rows the layout can show, honouring an explicit
    visible-item limit when one is supplied.
*/
size_t DialogLayout::visibleItems() const
{
    if (visibleItemLimit > 0)
    {
        return static_cast<size_t>(visibleItemLimit);
    }
    return uiVisibleItems(listHeight(), lineHeight);
}
//!

/*!
    Dialog Max Content Chars

    !_method

    ----

    Returns a safe character budget for dialog text after reserving space for
    labels or prefixes.
*/
int DialogLayout::maxContentChars(int reservedChars) const
{
    return std::max(4, calculateDialogContentLength(dims) - reservedChars);
}
//!

/*!
    Make Dialog Layout

    !_method

    ----

    Builds a DialogLayout from window dimensions, preferred dialog size, and
    optional line/scroll settings.
*/
DialogLayout makeDialogLayout(int windowWidth, int windowHeight, int preferredWidth, int preferredHeight,
                              int lineHeight, int listTop, int footerHeight, int visibleItemLimit)
{
    DialogLayout layout;
    layout.dims = calculateDialogDimensions(windowWidth, windowHeight, preferredWidth, preferredHeight);
    layout.lineHeight = std::max(1, lineHeight);
    layout.listTop = std::max(0, listTop);
    layout.footerHeight = std::max(0, footerHeight);
    layout.visibleItemLimit = std::max(0, visibleItemLimit);
    return layout;
}
//!

DialogLayout makeAddBookmarkLayout(int windowWidth, int windowHeight, bool nameMode)
{
    const int listTop { nameMode ? 116 : 60 };
    return makeDialogLayout(windowWidth, windowHeight, 400, 300, 18, listTop, 20, 9);
}

/*!
    UI Visible Items

    !_method

    ----

    Converts an available pixel height into a minimum of one visible row.
*/
size_t uiVisibleItems(int availableHeight, int lineHeight)
{
    if (lineHeight <= 0 || availableHeight <= 0)
    {
        return 1;
    }

    int count { availableHeight / lineHeight };
    return count < 1 ? 1 : static_cast<size_t>(count);
}
//!

/*!
    UI Visible Range

    !_method

    ----

    Clamps a scroll offset to an item count and returns the half-open range of
    visible item indexes.
*/
ScrollRange uiVisibleRange(size_t itemCount, size_t scrollOffset, size_t visibleItems)
{
    visibleItems = std::max<size_t>(1, visibleItems);
    size_t start { std::min(scrollOffset, itemCount) };
    size_t end { std::min(start + visibleItems, itemCount) };
    return { start, end };
}
//!

/*!
    UI Ensure Visible

    !_method

    ----

    Clamps selection and scroll offset together so the selected item stays
    inside the visible range.
*/
void uiEnsureVisible(size_t& selectedItem, size_t& scrollOffset, size_t itemCount, size_t visibleItems)
{
    visibleItems = std::max<size_t>(1, visibleItems);

    if (itemCount == 0)
    {
        selectedItem = 0;
        scrollOffset = 0;
        return;
    }

    if (selectedItem >= itemCount)
    {
        selectedItem = itemCount - 1;
    }

    size_t maxOffset { itemCount > visibleItems ? itemCount - visibleItems : 0 };
    scrollOffset = std::min(scrollOffset, maxOffset);

    if (selectedItem < scrollOffset)
    {
        scrollOffset = selectedItem;
    }
    else if (selectedItem >= scrollOffset + visibleItems)
    {
        scrollOffset = selectedItem - visibleItems + 1;
    }
}
//!

/*!
    UI Fit Text

    !_method

    ----

    Sanitizes line breaks and trims text to a dialog character budget.
*/
std::string uiFitText(const std::string& text, int maxChars)
{
    size_t limit { static_cast<size_t>(std::max(4, maxChars)) };
    std::string result { text };
    for (char& c : result)
    {
        if (c == '\n' || c == '\r')
        {
            c = ' ';
        }
    }
    if (result.length() > limit)
    {
        result = smartTrim(result, limit);
    }
    return result;
}
//!

/*!
    UI Fit Lines

    !_method

    ----

    Applies uiFitText to a collection of dialog strings.
*/
std::vector<std::string> uiFitLines(const std::vector<std::string>& lines, int maxChars)
{
    std::vector<std::string> fitted;
    fitted.reserve(lines.size());
    for (const auto& line : lines)
    {
        fitted.push_back(uiFitText(line, maxChars));
    }
    return fitted;
}
//!
