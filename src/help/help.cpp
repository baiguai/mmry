#include "help.h"
#include "../config/keys_config.h"

#include <set>

#ifdef __linux__
#include <X11/Xlib.h>
extern Display* display;
extern Window window;
extern GC gc;
#endif


std::vector<HelpTopic> helpTopicsCache;
std::string helpFilterText;


#ifdef __linux__
/*!
    Draw Help Topic

    !_method

    ----

    Linux/X11 overload that draws a single help topic row if it falls within
    the visible content bounds.
*/
void drawHelpTopic(HDC /*hdc*/, int x, int y, int contentTop, int contentBottom, const std::string& topic)
{
    if (y >= contentTop && y < contentBottom)
    {
        XDrawString(display, window, gc, x, y, topic.c_str(), topic.length());
    }
}
//!
#endif

#ifdef _WIN32
/*!
    Draw Help Topic

    !_method

    ----

    Win32 overload that draws a single help topic row within visible bounds
    using GDI `DrawTextA`.
*/
void drawHelpTopic(HDC hdc, int x, int y, int contentTop, int contentBottom, const std::string& topic)
{
    if (hdc && y >= contentTop && y < contentBottom)
    {
        RECT rc;
        rc.left   = x;
        rc.top    = y - 12;     // baseline to bounding box adjustment
        rc.right  = x + 2000;   // wide; parent clipping restricts it
        rc.bottom = y + 4;

        DrawTextA(
            hdc,
            topic.c_str(),
            (int)topic.length(),
            &rc,
            DT_LEFT | DT_NOPREFIX | DT_SINGLELINE
        );
    }
}
//!
#endif

#ifdef __APPLE__
        // (If we eventually implement macOS)
#endif

/*!
    Draw Help Topic

    !_method

    ----

    Linux/X11 overload that draws a single help topic row or section header at
    the given position, applying theme colors and font metrics.
*/
std::vector<HelpDrawLine> buildHelpDrawLines(int lineHeight, int gap)
{
    (void)lineHeight;

    if (helpTopicsCache.empty())
    {
        buildHelpTopicsCache();
    }

    std::vector<HelpDrawLine> lines;
    std::string filterQuery = helpFilterText;

    if (!filterQuery.empty() && filterQuery[0] == keys::regexPrefix()[0])
    {
        std::vector<HelpTopic> regexTopics = keys::buildRegexHelpTopics();
        for (size_t i = 0; i < regexTopics.size(); ++i)
        {
            HelpDrawLine line;
            line.atTitleLeft = regexTopics[i].isHeader;
            line.leadGap = regexTopics[i].isHeader ? gap : 0;
            line.text = regexTopics[i].description.empty()
                ? regexTopics[i].key
                : (regexTopics[i].key + "  -  " + regexTopics[i].description);
            lines.push_back(line);
        }
        return lines;
    }

    bool keysOnly = false;
    std::string keysOnlyPrefix = keys::keysOnlyPrefix();
    if (!keysOnlyPrefix.empty() && filterQuery.rfind(keysOnlyPrefix, 0) == 0)
    {
        keysOnly = true;
        filterQuery = filterQuery.substr(keysOnlyPrefix.size());
    }
    std::string lowerQuery = stringToLower(filterQuery);

    std::set<std::string> matchedSections;
    if (!keysOnly && !lowerQuery.empty())
    {
        for (const auto& topic : helpTopicsCache)
        {
            if (topic.isHeader && stringToLower(topic.key).find(lowerQuery) != std::string::npos)
            {
                matchedSections.insert(topic.sectionId);
            }
        }
    }

    std::vector<HelpTopic> filtered;
    for (const auto& topic : helpTopicsCache)
    {
        if (topic.isHeader)
        {
            filtered.push_back(topic);
        }
        else
        {
            if (!keysOnly && matchedSections.count(topic.sectionId) > 0)
            {
                filtered.push_back(topic);
                continue;
            }

            std::string keyLower = stringToLower(topic.key);
            std::string descLower = stringToLower(topic.description);
            if (keysOnly)
            {
                if (keyLower.find(lowerQuery) != std::string::npos)
                {
                    filtered.push_back(topic);
                }
            }
            else
            {
                if (keyLower.find(lowerQuery) != std::string::npos || descLower.find(lowerQuery) != std::string::npos)
                {
                    filtered.push_back(topic);
                }
            }
        }
    }

    for (const auto& topic : filtered)
    {
        HelpDrawLine line;
        line.atTitleLeft = topic.isHeader;
        line.leadGap = topic.isHeader ? gap : 0;
        line.text = topic.isHeader ? topic.key : (topic.key + "  -  " + topic.description);
        lines.push_back(line);
    }

    return lines;
}
//!

/*!
    Draw All Help Topics

    !_method

    ----

    Draws all visible help lines for the current scroll offset and dialog size
    on Win32, dispatching per-line rendering to the platform draw helper.
*/
void drawAllHelpTopics(HDC hdc, int titleLeft, int topicLeft, int lineHeight, int gap, int y, int contentTop, int contentBottom)
{
    std::vector<HelpDrawLine> lines = buildHelpDrawLines(lineHeight, gap);

    for (const auto& line : lines)
    {
        y += line.leadGap;
        drawHelpTopic(hdc, line.atTitleLeft ? titleLeft : topicLeft, y, contentTop, contentBottom, line.text);
        y += lineHeight;
    }
}
//!

/*!
    Measure Help Content Height

    !_method

    ----

    Computes total pixel height of help content for current filter/topics,
    including line heights and section gaps, used for scroll clamping.
*/
int measureHelpContentHeight(int lineHeight, int gap)
{
    std::vector<HelpDrawLine> lines = buildHelpDrawLines(lineHeight, gap);

    int height = 0;
    for (const auto& line : lines)
    {
        height += line.leadGap + lineHeight;
    }
    return height;
}
//!

/*!
    Build Help Topics Cache

    !_method

    ----

    Builds or refreshes cached help topic lists from `keys::buildHelpTopics()`
    and regex topics, avoiding repeated parsing during rendering/scrolling.
*/
void buildHelpTopicsCache()
{
    helpTopicsCache = keys::buildHelpTopics();
}
//!
