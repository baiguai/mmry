#include "../clipboard/clipboard_manager.h"

/*!
    Load Bookmark Groups

    !_method

    ----

    Loads bookmark group paths from `bookmarks.txt` into `bookmarkGroups`.
    Falls back to a single `default` group when no valid groups are found.
*/
void ClipboardManager::loadBookmarkGroups()
{
    std::string bookmarkFile { config.bookmarksDir + "/bookmarks.txt" };
    std::ifstream file(bookmarkFile);
    bookmarkGroups.clear();

    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            size_t pos { line.find('|') };
            if (pos != std::string::npos && pos > 0)
            {
                std::string group { line.substr(0, pos) };
                if (!group.empty())
                {
                    bookmarkGroups.push_back(group);
                }
            }
        }
        file.close();
    }

    if (bookmarkGroups.empty())
    {
        bookmarkGroups.push_back("default");
    }
}
//!

/*!
    Save Bookmark Groups

    !_method

    ----

    Writes the in-memory bookmark group list to `bookmarks.txt`, preserving
    group paths in `group|0` format.
*/
void ClipboardManager::saveBookmarkGroups()
{
    std::string bookmarkFile { config.bookmarksDir + "/bookmarks.txt" };
    std::ofstream file(bookmarkFile);

    if (file.is_open())
    {
        for (const auto& group : bookmarkGroups)
        {
            file << group << "|0\n";
        }
        file.close();
    }
}
//!

/*!
    Bookmark File For Group

    !_method

    ----

    Resolves the on-disk file path for a bookmark group. Nested group paths are
    percent-encoded (`/` and `%`) to produce a safe flat filename.
*/
std::string ClipboardManager::bookmarkFileForGroup(const std::string& groupPath) const
{
    std::string name { groupPath };

    if (name.find('/') != std::string::npos)
    {
        std::string encoded;
        encoded.reserve(name.length());
        for (char c : name)
        {
            if (c == '%')
            {
                encoded += "%25";
            }
            else if (c == '/')
            {
                encoded += "%2F";
            }
            else
            {
                encoded += c;
            }
        }
        name = encoded;
    }

    return config.bookmarksDir + "/bookmarks_" + name + ".txt";
}
//!

/*!
    Parent Group Path

    !_method

    ----

    Returns the parent path of a bookmark group, or empty string when the group
    is at the root level.
*/
std::string ClipboardManager::parentGroupPath(const std::string& groupPath) const
{
    size_t pos { groupPath.rfind('/') };
    if (pos == std::string::npos)
    {
        return "";
    }
    return groupPath.substr(0, pos);
}
//!

/*!
    Group Name

    !_method

    ----

    Extracts the leaf name from a bookmark group path for display in bookmark
    dialogs.
*/
std::string ClipboardManager::groupName(const std::string& groupPath) const
{
    size_t pos { groupPath.rfind('/') };
    if (pos == std::string::npos)
    {
        return groupPath;
    }
    return groupPath.substr(pos + 1);
}
//!

/*!
    Join Group Path

    !_method

    ----

    Builds a child group path from parent and name, handling the root case.
*/
std::string ClipboardManager::joinGroupPath(const std::string& parentPath, const std::string& name) const
{
    if (parentPath.empty())
    {
        return name;
    }
    return parentPath + "/" + name;
}
//!

/*!
    Get Bookmark Clip Lines

    !_method

    ----

    Reads raw `timestamp|content` lines for a bookmark group file. Returns an
    empty vector when the file is missing or unreadable.
*/
std::vector<std::string> ClipboardManager::getBookmarkClipLines(const std::string& groupPath) const
{
    std::vector<std::string> lines;
    std::ifstream file(bookmarkFileForGroup(groupPath));

    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
    }

    return lines;
}
//!

/*!
    Set Bookmark Clip Lines

    !_method

    ----

    Rewrites a bookmark group's file with the provided raw lines, used after
    deleting or reordering bookmarked clips.
*/
void ClipboardManager::setBookmarkClipLines(const std::string& groupPath, const std::vector<std::string>& lines) const
{
    std::ofstream file(bookmarkFileForGroup(groupPath));

    if (file.is_open())
    {
        for (const auto& line : lines)
        {
            file << line << "\n";
        }
        file.close();
    }
}
//!

/*!
    Get Bookmark Entries

    !_method

    ----

    Builds the display list for a bookmark path: child groups first, then clips
    from that group's file. Applies optional case-insensitive filter to group
    names and decrypted clip content.
*/
std::vector<BookmarkEntry> ClipboardManager::getBookmarkEntries(const std::string& parentPath, const std::string& filter) const
{
    std::vector<BookmarkEntry> entries;
    std::string lowerFilter { stringToLower(filter) };

    for (const auto& group : bookmarkGroups)
    {
        if (parentGroupPath(group) != parentPath)
        {
            continue;
        }

        std::string name { groupName(group) };
        if (!lowerFilter.empty() && stringToLower(name).find(lowerFilter) == std::string::npos)
        {
            continue;
        }

        BookmarkEntry entry;
        entry.isGroup = true;
        entry.path = group;
        entry.display = name;
        entries.push_back(entry);
    }

    for (const auto& line : getBookmarkClipLines(parentPath))
    {
        size_t pos { line.find('|') };
        if (pos == std::string::npos || pos == 0)
        {
            continue;
        }

        std::string encrypted { line.substr(pos + 1) };
        std::string content { encrypted };
        try
        {
            content = decrypt(encrypted, config);
        }
        catch (...)
        {
        }

        if (!lowerFilter.empty() && stringToLower(content).find(lowerFilter) == std::string::npos)
        {
            continue;
        }

        BookmarkEntry entry;
        entry.content = content;
        entry.display = content;
        entries.push_back(entry);
    }

    return entries;
}
//!

/*!
    Add Clip To Bookmark Group

    !_method

    ----

    Appends an encrypted clipboard entry to the specified bookmark group file
    with a current timestamp prefix.
*/
void ClipboardManager::addClipToBookmarkGroup(const std::string& groupPath, const std::string& content)
{
    std::ofstream file(bookmarkFileForGroup(groupPath), std::ios::app);

    if (file.is_open())
    {
        auto timestamp { std::chrono::system_clock::now().time_since_epoch().count() };
        std::string contentToSave { encrypt(content, config) };
        file << timestamp << "|" << contentToSave << "\n";
        file.close();
    }
}
//!

/*!
    Delete Bookmark Group

    !_method

    ----

    Recursively deletes a bookmark group subtree: removes child groups, unlinks
    the group's data file, and removes the path from `bookmarkGroups`.
*/
void ClipboardManager::deleteBookmarkGroup(const std::string& groupPath)
{
    std::vector<std::string> children;
    for (const auto& group : bookmarkGroups)
    {
        if (parentGroupPath(group) == groupPath)
        {
            children.push_back(group);
        }
    }

    for (const auto& child : children)
    {
        deleteBookmarkGroup(child);
    }

    std::string bookmarkFile { bookmarkFileForGroup(groupPath) };
    unlink(bookmarkFile.c_str());
    bookmarkGroups.erase(std::remove(bookmarkGroups.begin(), bookmarkGroups.end(), groupPath), bookmarkGroups.end());
}
//!
