#include "help.h"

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

    Handles draw help topic behavior.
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

    Handles draw help topic behavior.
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
    Build Help Draw Lines

    !_method

    ----

    Handles build help draw lines behavior.
*/
std::vector<HelpDrawLine> buildHelpDrawLines(int lineHeight, int gap)
{
    if (helpTopicsCache.empty())
    {
        buildHelpTopicsCache();
    }

    std::vector<HelpDrawLine> lines;
    std::string filterQuery = helpFilterText;

    // Show REGEX examples when filter starts with '!'
    if (!filterQuery.empty() && filterQuery[0] == '!')
    {
        const std::vector<std::pair<std::string, std::string>> regexExamples = {
            {"REGEX Examples (type after /! in main window):", ""},
            {"(regex matches are multi-line)", ""},
            {R"(!hello)", "Clips containing \"hello\""},
            {R"(!^hello)", "Clips starting with \"hello\""},
            {R"(!hello$)", "Clips ending with \"hello\""},
            {R"(!^hello$)", "Clips exactly equal to \"hello\""},
            {R"(![Hh]ello)", "Clips with \"Hello\" or \"hello\""},
            {R"(!\bhello\b)", "Clips where \"hello\" is a whole word"},
            {R"(!hello.*world)", "Clips with \"hello\" then \"world\""},
            {R"(!hello|world)", "Clips with \"hello\" or \"world\""},
            {R"(!(?=.*hello)(?=.*world))", "Clips with both \"hello\" and \"world\""},
            {R"(!^(?=.*hello)(?=.*world).*$)", "Clips with both (any order)"},
            {R"(!^.{100,}$)", "Clips with 100+ characters"},
            {R"(!^.{0,10}$)", "Clips with 10 or fewer characters"},
            {R"(!\d+)", "Clips containing digits"},
            {R"(!\d{3}-\d{3}-\d{4})", "Clips matching phone number pattern"},
            {R"(!\w+@\w+\.\w+)", "Clips with email-like patterns"},
            {R"(!http\S+)", "Clips containing URLs"},
            {R"(!\s+)", "Clips with whitespace"},
            {R"(!^[ \t]*$)", "Clips that are blank/whitespace-only"},
            {R"(!^\- )", "Clips starting with \"- \" (list items)"},
        };

        for (size_t i = 0; i < regexExamples.size(); ++i)
        {
            const auto& [text, desc] = regexExamples[i];
            HelpDrawLine line;
            line.atTitleLeft = (i <= 1);
            line.leadGap = 0;
            line.text = (i <= 1) ? text : (text + "  -  " + desc);
            lines.push_back(line);
        }

        // The original layout inserted a gap after each of the first two lines.
        for (size_t i = 0; i <= 1 && i + 1 < lines.size(); ++i)
        {
            lines[i + 1].leadGap += gap;
        }

        return lines;
    }

    bool keysOnly = false;
    if (!filterQuery.empty() && filterQuery[0] == ':')
    {
        keysOnly = true;
        filterQuery = filterQuery.substr(1);
    }
    std::string lowerQuery = stringToLower(filterQuery);

    std::vector<HelpTopic> filtered;
    for (const auto& topic : helpTopicsCache)
    {
        if (topic.isHeader)
        {
            filtered.push_back(topic);
        }
        else
        {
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

    lines.push_back({true, lineHeight, "Global Hotkey:"});
    lines.push_back({false, 0, "Ctrl+Alt+C     - Show/hide window"});

    return lines;
}
//!

/*!
    Draw All Help Topics

    !_method

    ----

    Handles draw all help topics behavior.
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

    Handles measure help content height behavior.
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

    Handles build help topics cache behavior.
*/
void buildHelpTopicsCache()
{
    helpTopicsCache.clear();

    helpTopicsCache.push_back({"Main Window:", "", true});
    helpTopicsCache.push_back({"j/k", "Navigate items", false});
    helpTopicsCache.push_back({"g/G", "Top/bottom", false});
    helpTopicsCache.push_back({"/", "Filter mode (! for REGEX; ?! for examples)", false});
    helpTopicsCache.push_back({"m", "Bookmark groups / add clip to group", false});
    helpTopicsCache.push_back({"`", "View bookmarks", false});
    helpTopicsCache.push_back({"p", "Pin clip", false});
    helpTopicsCache.push_back({"'", "View pinned clips", false});
    helpTopicsCache.push_back({"i", "Edit current clip", false});
    helpTopicsCache.push_back({"?", "This help", false});
    helpTopicsCache.push_back({"Shift+d", "Delete item", false});
    helpTopicsCache.push_back({"Shift+q", "Quit", false});
    helpTopicsCache.push_back({"Enter", "Copy item", false});
    helpTopicsCache.push_back({"Escape", "Hide window", false});

    helpTopicsCache.push_back({"Filter Mode:", "", true});
    helpTopicsCache.push_back({"Type text", "Filter items", false});
    helpTopicsCache.push_back({"Backspace", "Delete char", false});
    helpTopicsCache.push_back({"Up/down arrow", "Navigate items", false});
    helpTopicsCache.push_back({"Delete", "Delete item", false});
    helpTopicsCache.push_back({"Enter", "Copy item", false});
    helpTopicsCache.push_back({"Escape", "Exit filter", false});

    helpTopicsCache.push_back({"Pinned Clips:", "", true});
    helpTopicsCache.push_back({"j/k", "Navigate items", false});
    helpTopicsCache.push_back({"g/G", "Top/bottom", false});
    helpTopicsCache.push_back({"Shift+d", "Delete item", false});
    helpTopicsCache.push_back({"Enter", "Copy item", false});
    helpTopicsCache.push_back({"Escape", "Exit pinned clips", false});

    helpTopicsCache.push_back({"Bookmark Group Dialog:", "", true});
    helpTopicsCache.push_back({"a", "Create child group here", false});
    helpTopicsCache.push_back({"l/h", "Enter group / go to parent", false});
    helpTopicsCache.push_back({"D", "Delete group recursively", false});
    helpTopicsCache.push_back({"j/k", "Navigate groups then clips", false});
    helpTopicsCache.push_back({"g/G", "Top/bottom", false});
    helpTopicsCache.push_back({"/", "Begin filtering groups and clips", false});
    helpTopicsCache.push_back({"Enter", "Add clip to current or selected group", false});
    helpTopicsCache.push_back({"Escape", "Exit filtering / Exit dialog", false});

    helpTopicsCache.push_back({"New Bookmark Group Name:", "", true});
    helpTopicsCache.push_back({"Type text", "Define group name", false});
    helpTopicsCache.push_back({"Backspace", "Delete char", false});
    helpTopicsCache.push_back({"Enter", "Create group", false});
    helpTopicsCache.push_back({"Escape", "Hide name field", false});

    helpTopicsCache.push_back({"View/Delete/Use Bookmarks Dialog", "", true});
    helpTopicsCache.push_back({"j/k", "Navigate groups then clips", false});
    helpTopicsCache.push_back({"g/G", "Top/bottom", false});
    helpTopicsCache.push_back({"l/h", "Enter group / go to parent", false});
    helpTopicsCache.push_back({"Shift+d", "Delete group recursively / delete clip", false});
    helpTopicsCache.push_back({"/", "Begin filtering groups and clips", false});
    helpTopicsCache.push_back({"Enter", "Enter group / copy clip", false});
    helpTopicsCache.push_back({"Escape", "Exit filtering / Exit dialog", false});

    helpTopicsCache.push_back({"Commands:", "", true});
    helpTopicsCache.push_back({":", "Activate commands", false});
    helpTopicsCache.push_back({"theme", "Select theme to apply", false});
    helpTopicsCache.push_back({"config", "Select config option or modify with: config key value", false});
    helpTopicsCache.push_back({"Enter", "Select config or apply change", false});
    helpTopicsCache.push_back({"Example: config max_clips 1000", "", false});
    helpTopicsCache.push_back({"Escape", "Cancel command", false});

    helpTopicsCache.push_back({"Help Window:", "", true});
    helpTopicsCache.push_back({"/", "Filter help topics (prefix ':' to search keys only)", false});
    helpTopicsCache.push_back({"j/k or arrows", "Scroll down/up", false});
    helpTopicsCache.push_back({"g/G", "Go to top/bottom", false});
    helpTopicsCache.push_back({"Escape", "Close help", false});
}
//!
