#include "../clipboard_manager.h"

bool ClipboardManager::key_marks_show()
{
    viewBookmarksDialogVisible = false;
    filterBookmarksMode = false;
    filterBookmarksText.clear();
    viewBookmarkCurrentPath.clear();
    drawConsole();
    return true;
}

bool ClipboardManager::key_marks_down()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (!entries.empty() && selectedViewBookmarkGroup < entries.size() - 1)
    {
        selectedViewBookmarkGroup++;
        updateScrollOffset();
        drawConsole();
    }
    return true;
}

bool ClipboardManager::key_marks_up()
{
    if (selectedViewBookmarkGroup > 0)
    {
        selectedViewBookmarkGroup--;
        updateScrollOffset();
        drawConsole();
    }
    return true;
}

bool ClipboardManager::key_marks_top()
{
    selectedViewBookmarkGroup = 0;
    viewBookmarksScrollOffset = 0;
    drawConsole();
    return true;
}

bool ClipboardManager::key_marks_bottom()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (!entries.empty())
    {
        selectedViewBookmarkGroup = entries.size() - 1;
        updateScrollOffset();
        drawConsole();
    }
    return true;
}

bool ClipboardManager::key_marks_delete()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (selectedViewBookmarkGroup >= entries.size())
    {
        return true;
    }

    const auto& selected { entries[selectedViewBookmarkGroup] };

    if (selected.isGroup)
    {
        deleteBookmarkGroup(selected.path);
        saveBookmarkGroups();
        filterBookmarksMode = false;
        filterBookmarksText.clear();
        auto remaining { getBookmarkEntries(viewBookmarkCurrentPath) };
        if (selectedViewBookmarkGroup >= remaining.size() && !remaining.empty())
        {
            selectedViewBookmarkGroup = remaining.size() - 1;
        }
        if (remaining.empty())
        {
            selectedViewBookmarkGroup = 0;
        }
        std::cout << "Deleted bookmark group and all clips: " << selected.path << "\n";
    }
    else
    {
        auto lines { getBookmarkClipLines(viewBookmarkCurrentPath) };
        for (size_t i = 0; i < lines.size(); ++i)
        {
            size_t pos { lines[i].find('|') };
            if (pos == std::string::npos || pos == 0)
            {
                continue;
            }

            std::string encrypted { lines[i].substr(pos + 1) };
            std::string content { encrypted };
            try
            {
                content = decrypt(encrypted, config);
            }
            catch (...)
            {
            }

            if (content == selected.content)
            {
                lines.erase(lines.begin() + static_cast<long>(i));
                setBookmarkClipLines(viewBookmarkCurrentPath, lines);
                std::cout << "Deleted bookmark item from group: "
                          << (viewBookmarkCurrentPath.empty() ? "default" : viewBookmarkCurrentPath) << "\n";
                break;
            }
        }

        auto remaining { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
        if (selectedViewBookmarkGroup >= remaining.size() && !remaining.empty())
        {
            selectedViewBookmarkGroup = remaining.size() - 1;
        }
        if (remaining.empty())
        {
            selectedViewBookmarkGroup = 0;
        }
    }

    updateScrollOffset();
    drawConsole();
    return true;
}

bool ClipboardManager::key_marks_copy()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (selectedViewBookmarkGroup >= entries.size() || entries[selectedViewBookmarkGroup].isGroup)
    {
        return true;
    }

    std::string content { entries[selectedViewBookmarkGroup].content };
    copyToClipboard(content);

    int lines { countLines(content) };
    if (lines > 1)
    {
        std::cout << "Copied " << lines << " lines from bookmark\n";
    }
    else
    {
        std::cout << "Copied from bookmark: " << content.substr(0, 50) << "...\n";
    }

    viewBookmarksDialogVisible = false;
    filterBookmarksMode = false;
    filterBookmarksText.clear();
    viewBookmarkCurrentPath.clear();
    hideWindow();
    return true;
}

bool ClipboardManager::key_marks_activate()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (selectedViewBookmarkGroup >= entries.size())
    {
        return true;
    }

    if (entries[selectedViewBookmarkGroup].isGroup)
    {
        return key_marks_enter_group();
    }
    return key_marks_copy();
}

bool ClipboardManager::key_marks_enter_group()
{
    auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
    if (selectedViewBookmarkGroup >= entries.size() || !entries[selectedViewBookmarkGroup].isGroup)
    {
        return true;
    }

    viewBookmarkCurrentPath = entries[selectedViewBookmarkGroup].path;
    selectedViewBookmarkGroup = 0;
    viewBookmarksScrollOffset = 0;
    filterBookmarksMode = false;
    filterBookmarksText.clear();
    drawConsole();
    return true;
}

bool ClipboardManager::key_marks_parent_group()
{
    if (viewBookmarkCurrentPath.empty())
    {
        return true;
    }

    std::string parentPath { parentGroupPath(viewBookmarkCurrentPath) };
    std::string childPath { viewBookmarkCurrentPath };
    viewBookmarkCurrentPath = parentPath;
    selectedViewBookmarkGroup = 0;
    viewBookmarksScrollOffset = 0;
    filterBookmarksMode = false;
    filterBookmarksText.clear();

    auto entries { getBookmarkEntries(parentPath) };
    for (size_t i = 0; i < entries.size(); ++i)
    {
        if (entries[i].isGroup && entries[i].path == childPath)
        {
            selectedViewBookmarkGroup = i;
            break;
        }
    }

    updateScrollOffset();
    drawConsole();
    return true;
}
