#include "../clipboard_manager.h"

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

std::string ClipboardManager::parentGroupPath(const std::string& groupPath) const
{
    size_t pos { groupPath.rfind('/') };
    if (pos == std::string::npos)
    {
        return "";
    }
    return groupPath.substr(0, pos);
}

std::string ClipboardManager::groupName(const std::string& groupPath) const
{
    size_t pos { groupPath.rfind('/') };
    if (pos == std::string::npos)
    {
        return groupPath;
    }
    return groupPath.substr(pos + 1);
}

std::string ClipboardManager::joinGroupPath(const std::string& parentPath, const std::string& name) const
{
    if (parentPath.empty())
    {
        return name;
    }
    return parentPath + "/" + name;
}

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
