#include "keys_config.h"
#include "../help/help.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <sys/stat.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <cstring>
#endif

namespace
{
    static const char* DEFAULT_KEYS_CONF = R"KEYS([settings]
keys_prefix=:
regex_prefix=!

[keys]
global.toggle_window=Ctrl+Alt+C
app.quit=Shift+Q
app.escape=Escape
repeat.digit=1,2,3,4,5,6,7,8,9
help.toggle=?
help.filter=/
help.backspace=Backspace
help.scroll_down=j,Down
help.scroll_up=k,Up
help.scroll_top=g
help.scroll_bottom=G
help.ignore_navigation=Left,Right,Home,End
edit.escape=Escape
edit.save=Ctrl+Return
edit.word_left=Ctrl+Left
edit.word_right=Ctrl+Right
edit.newline=Return
edit.backspace=Backspace
edit.delete=Delete
edit.cursor_up=Up
edit.cursor_down=Down
edit.cursor_left=Left
edit.cursor_right=Right
edit.home=Home
edit.end=End
marks.toggle=`
marks.filter=/
marks.escape=Escape
marks.activate=Return
marks.backspace=Backspace
marks.name=a
marks.create_group=Return
marks.name_backspace=Backspace
marks.filter_activate=Return
marks.delete=Shift+D
marks.enter_group=l
marks.parent_group=h
nav.down=j,Down
nav.up=k,Up
nav.top=g
nav.bottom=G
nav.delete=Shift+D
nav.activate=Return
nav.filter=/
nav.escape=Escape
nav.enter_group=l
nav.parent_group=h
filter.backspace=Backspace
filter.delete=Delete
filter.activate=Return
filter.down=Down
filter.up=Up
command.backspace=Backspace
command.activate=Return
command.down=Down
command.up=Up
command.detect=Space
theme.cancel=Escape
theme.apply=Return
theme.down=j,Down
theme.up=k,Up
theme.top=g
theme.bottom=G
config.cancel=Escape
config.apply=Return
config.down=j,Down
config.up=k,Up
config.top=g
config.bottom=G
main.down=j,Down
main.up=k,Up
main.top=g
main.bottom=G
main.delete=Shift+D
main.filter=/
main.command=:
main.copy=Return
main.addclip=m
main.help=?
main.marks=`
main.pin=p
main.edit=i
main.pins='

[help]
section=global|Global Hotkey|10
topic=global|Ctrl+Alt+C|Show/hide window|10
section=main|Main Window|20
topic=main|j/k or Down/Up|Navigate items|20
topic=main|g/G|Top/bottom|21
topic=main|/|Filter mode, ! for regex, ?! for examples|22
topic=main|m|Bookmark groups and add clip to group|23
topic=main|`|View bookmarks|24
topic=main|p|Pin clip|25
topic=main|'|View pinned clips|26
topic=main|i|Edit current clip|27
topic=main|?|This help|28
topic=main|Shift+D|Delete item|29
topic=main|Shift+Q|Quit|30
topic=main|Enter|Copy item|31
topic=main|Escape|Hide window|32
section=filter|Filter Mode|30
topic=filter|Type text|Filter items|30
topic=filter|Backspace|Delete char|31
topic=filter|Up/down arrow|Navigate items|32
topic=filter|Delete|Delete item|33
topic=filter|Enter|Copy item|34
topic=filter|Escape|Exit filter|35
section=pinned|Pinned Clips|40
topic=pinned|j/k or Down/Up|Navigate items|40
topic=pinned|g/G|Top/bottom|41
topic=pinned|Shift+D|Delete item|42
topic=pinned|Enter|Copy item|43
topic=pinned|Escape|Exit pinned clips|44
section=addmarks|Add To Bookmark Dialog|50
topic=addmarks|a|Create child group here|50
topic=addmarks|l/h|Enter group or go to parent|51
topic=addmarks|Shift+D|Delete group recursively|52
topic=addmarks|j/k or Down/Up|Navigate groups then clips|53
topic=addmarks|g/G|Top/bottom|54
topic=addmarks|/|Begin filtering groups and clips|55
topic=addmarks|Enter|Add clip to selected group|56
topic=addmarks|Escape|Exit filtering or dialog|57
section=addname|New Bookmark Group Name|60
topic=addname|Type text|Define group name|60
topic=addname|Backspace|Delete char|61
topic=addname|Enter|Create group|62
topic=addname|Escape|Hide name field|63
section=viewmarks|View/Delete/Use Bookmarks Dialog|70
topic=viewmarks|j/k or Down/Up|Navigate groups then clips|70
topic=viewmarks|g/G|Top/bottom|71
topic=viewmarks|l/h|Enter group or go to parent|72
topic=viewmarks|Shift+D|Delete group recursively or delete clip|73
topic=viewmarks|/|Begin filtering groups and clips|74
topic=viewmarks|Enter|Enter group or copy clip|75
topic=viewmarks|Escape|Exit filtering or dialog|76
section=commands|Commands|80
topic=commands|:|Activate commands|80
topic=commands|theme|Select theme to apply|81
topic=commands|config|Select config option or modify with config key value|82
topic=commands|Enter|Select config or apply change|83
topic=commands|Example: config max_clips 1000||84
topic=commands|Escape|Cancel command|85
section=help|Help Window|90
topic=help|/|Filter help topics, prefix : to search keys only|90
topic=help|j/k or Down/Up|Scroll down/up|91
topic=help|g/G|Go to top/bottom|92
topic=help|Escape|Close help|93
section=regex|REGEX Examples|100
topic=regex|REGEX Examples (type after /! in main window)||100
topic=regex|(regex matches are multi-line)||101
topic=regex|!hello|Clips containing hello|102
topic=regex|!^hello|Clips starting with hello|103
topic=regex|!hello$|Clips ending with hello|104
topic=regex|!^hello$|Clips exactly equal to hello|105
topic=regex|![Hh]ello|Clips with Hello or hello|106
topic=regex|!\bhello\b|Clips where hello is a whole word|107
topic=regex|!hello.*world|Clips with hello then world|108
topic=regex|!hello\|world|Clips with hello or world|109
topic=regex|!(?=.*hello)(?=.*world)|Clips with both hello and world|110
topic=regex|!^(?=.*hello)(?=.*world).*$|Clips with both in any order|111
topic=regex|!^.{100,}$|Clips with 100 or more characters|112
topic=regex|!^.{0,10}$|Clips with 10 or fewer characters|113
topic=regex|!\d+|Clips containing digits|114
topic=regex|!\d{3}-\d{3}-\d{4}|Clips matching phone number pattern|115
topic=regex|!\w+@\w+\.\w+|Clips with email-like patterns|116
topic=regex|!http\S+|Clips containing URLs|117
topic=regex|!\s+|Clips with whitespace|118
topic=regex|!^[ \t]*$|Clips that are blank or whitespace-only|119
topic=regex|!^- |Clips starting with - list items|120
)KEYS";

    struct HelpEntry
    {
        std::string sectionId;
        bool isHeader{false};
        std::string key;
        std::string description;
        int order{0};
    };

    struct ConfigData
    {
        std::map<std::string, std::vector<std::string>> bindings;
        std::map<std::string, std::vector<std::string>> rawBindings;
        std::map<std::string, std::string> settings;
        std::vector<HelpEntry> help;
        bool loaded{false};
    };

/*!
    Config Data

    !_method

    ----

    Returns the process-wide parsed keys configuration singleton. Lazily
    initialized on first use and shared by all key lookup/loading helpers.
*/
    ConfigData& configData()
    {
        static ConfigData data;
        return data;
    }
    //!

/*!
    Trim

    !_method

    ----

    Removes leading and trailing whitespace/control-space characters from a
    config line fragment before parsing.
*/
    std::string trim(const std::string& value)
    {
        size_t start = value.find_first_not_of(" \t\r\n");
        if (start == std::string::npos)
        {
            return "";
        }
        size_t end = value.find_last_not_of(" \t\r\n");
        return value.substr(start, end - start + 1);
    }
    //!

/*!
    To Lower

    !_method

    ----

    Returns a lowercase copy of a string for case-insensitive config keys,
    section names, and token comparison.
*/
    std::string toLower(const std::string& value)
    {
        std::string result = value;
        std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c)
        {
            return static_cast<char>(std::tolower(c));
        });
        return result;
    }
    //!

/*!
    To Upper

    !_method

    ----

    Returns an uppercase copy of a string, used when normalizing key token
    names to canonical form.
*/
    std::string toUpper(const std::string& value)
    {
        std::string result = value;
        std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        });
        return result;
    }
    //!

/*!
    Split Plain

    !_method

    ----

    Splits a string by a delimiter without escape handling, trimming each part.
    Used for token lists and modifier+key decomposition.
*/
    std::vector<std::string> splitPlain(const std::string& value, char delimiter)
    {
        std::vector<std::string> parts;
        std::stringstream stream(value);
        std::string part;
        while (std::getline(stream, part, delimiter))
        {
            parts.push_back(trim(part));
        }
        return parts;
    }
    //!

/*!
    Split Escaped

    !_method

    ----

    Splits a string by delimiter while honoring backslash escapes (e.g. `\|`).
    Used for help entries where descriptions may contain separators.
*/
    std::vector<std::string> splitEscaped(const std::string& value, char delimiter)
    {
        std::vector<std::string> parts;
        std::string current;

        for (size_t i = 0; i < value.size(); ++i)
        {
            char c = value[i];
            if (c == '\\' && i + 1 < value.size() && value[i + 1] == delimiter)
            {
                current += delimiter;
                ++i;
            }
            else if (c == delimiter)
            {
                parts.push_back(trim(current));
                current.clear();
            }
            else
            {
                current += c;
            }
        }

        parts.push_back(trim(current));
        return parts;
    }
    //!

/*!
    To Integer

    !_method

    ----

    Parses an integer with fallback on conversion failure. Used for help entry
    ordering and other numeric config fields.
*/
    int toInteger(const std::string& value, int fallback)
    {
        try
        {
            return std::stoi(value);
        }
        catch (...)
        {
            return fallback;
        }
    }
    //!

/*!
    Canonical Token

    !_method

    ----

    Normalizes a key binding token into canonical form (modifiers ordered,
    aliases like Enter/Esc normalized, case conventions applied). This allows
    config bindings and runtime key values to match reliably.
*/
    std::string canonicalToken(const std::string& token)
    {
        std::vector<std::string> parts = splitPlain(token, '+');
        if (parts.empty())
        {
            return "";
        }

        bool control = false;
        bool alt = false;
        bool shift = false;
        std::string base;

        for (const std::string& part : parts)
        {
            std::string lowerPart = toLower(part);
            if (lowerPart == "ctrl" || lowerPart == "control")
            {
                control = true;
            }
            else if (lowerPart == "alt")
            {
                alt = true;
            }
            else if (lowerPart == "shift")
            {
                shift = true;
            }
            else if (base.empty())
            {
                base = part;
            }
        }

        if (base.empty())
        {
            return "";
        }

        std::string lowerBase = toLower(base);
        if (lowerBase == "enter")
        {
            lowerBase = "return";
        }
        else if (lowerBase == "esc")
        {
            lowerBase = "escape";
        }

        static const std::vector<std::string> namedKeys = {
            "return", "escape", "backspace", "delete", "space",
            "up", "down", "left", "right", "home", "end"
        };

        std::string canonical = lowerBase;
        if (lowerBase.find('_') != std::string::npos)
        {
            canonical = toUpper(lowerBase);
        }
        else if (std::find(namedKeys.begin(), namedKeys.end(), lowerBase) != namedKeys.end())
        {
            canonical = toUpper(lowerBase);
        }
        else if (lowerBase.size() == 1)
        {
            canonical = shift ? toUpper(lowerBase) : base;
        }

        if (control)
        {
            canonical = "CONTROL_" + canonical;
        }
        if (alt)
        {
            canonical = "ALT_" + canonical;
        }
        if (shift && canonical.size() == 1)
        {
            canonical = toUpper(canonical);
        }

        return canonical;
    }
    //!

/*!
    Parse Text

    !_method

    ----

    Parses keys.conf text into the target ConfigData structure. Handles
    `[settings]`, `[keys]`, and `[help]` sections, including canonical binding
    tokens, raw bindings, settings, and help metadata rows.
*/
    void parseText(const std::string& text, ConfigData& target)
    {
        std::string section;
        std::stringstream stream(text);
        std::string line;

        while (std::getline(stream, line))
        {
            line = trim(line);
            if (line.empty() || line[0] == ';' || line[0] == '#')
            {
                continue;
            }

            if (line.front() == '[' && line.back() == ']')
            {
                section = toLower(trim(line.substr(1, line.size() - 2)));
                continue;
            }

            size_t equals = line.find('=');
            if (equals == std::string::npos)
            {
                continue;
            }

            std::string name = trim(line.substr(0, equals));
            std::string value = trim(line.substr(equals + 1));

            if (section == "settings")
            {
                target.settings[toLower(name)] = value;
                continue;
            }

            if (section == "keys")
            {
                std::vector<std::string> tokens = splitPlain(value, ',');
                std::vector<std::string> canonicalTokens;
                for (const std::string& token : tokens)
                {
                    std::string canonical = canonicalToken(token);
                    if (!canonical.empty())
                    {
                        canonicalTokens.push_back(canonical);
                    }
                }
                target.rawBindings[toLower(name)] = tokens;
                target.bindings[toLower(name)] = canonicalTokens;
                continue;
            }

            if (section == "help")
            {
                std::vector<std::string> fields = splitEscaped(value, '|');
                if (name == "section" && fields.size() >= 3)
                {
                    target.help.push_back({fields[0], true, fields[1], "", toInteger(fields[2], 0)});
                }
                else if (name == "topic" && fields.size() >= 4)
                {
                    target.help.push_back({fields[0], false, fields[1], fields[2], toInteger(fields[3], 0)});
                }
            }
        }

        target.loaded = true;
    }
    //!

/*!
    Install Defaults

    !_method

    ----

    Resets in-memory key config to built-in defaults by clearing all maps/help
    entries and reparsing `DEFAULT_KEYS_CONF`.
*/
    void installDefaults()
    {
        ConfigData& target = configData();
        target.bindings.clear();
        target.rawBindings.clear();
        target.settings.clear();
        target.help.clear();
        parseText(DEFAULT_KEYS_CONF, target);
    }
    //!

/*!
    Executable Dir

    !_method

    ----

    Resolves the directory containing the running executable (Win32
    GetModuleFileName, Linux /proc/self/exe, macOS _NSGetExecutablePath).
    Falls back to "." when the path cannot be determined.
*/
    std::string executableDir()
    {
        std::string path;

#ifdef _WIN32
        char buffer[MAX_PATH] = {};
        DWORD length = GetModuleFileNameA(nullptr, buffer, MAX_PATH);
        if (length > 0)
        {
            path = buffer;
        }
#elif __linux__
        char buffer[4096] = {};
        ssize_t length = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
        if (length != -1)
        {
            buffer[length] = '\0';
            path = buffer;
        }
#elif __APPLE__
        uint32_t size = 0;
        _NSGetExecutablePath(nullptr, &size);
        std::string buffer(size, '\0');
        if (_NSGetExecutablePath(&buffer[0], &size) == 0)
        {
            buffer.resize(std::strlen(buffer.c_str()));
            path = buffer;
        }
#endif

        size_t separator = path.find_last_of("/\\");
        if (separator == std::string::npos)
        {
            return ".";
        }
        return path.substr(0, separator);
    }
    //!

/*!
    Ensure Directory

    !_method

    ----

    Creates a directory if it does not already exist, using platform-specific
    mkdir permissions/semantics. Errors are ignored because callers handle
    missing-file fallback.
*/
    void ensureDirectory(const std::string& path)
    {
        struct stat info = {};
        if (stat(path.c_str(), &info) == 0)
        {
            return;
        }

#ifdef _WIN32
        mkdir(path.c_str());
#else
        mkdir(path.c_str(), 0755);
#endif
    }
    //!

/*!
    Write Default File

    !_method

    ----

    Writes the embedded `DEFAULT_KEYS_CONF` text to the given keys.conf path
    when no user config file is present.
*/
    void writeDefaultFile(const std::string& path)
    {
        std::ofstream file(path);
        if (file.is_open())
        {
            file << DEFAULT_KEYS_CONF;
        }
    }
    //!

/*!
    Load File

    !_method

    ----

    Reads a keys.conf file from disk, clears current config data, and parses it
    into bindings/settings/help structures. Returns false if the file cannot be
    opened.
*/
    bool loadFile(const std::string& path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        ConfigData& target = configData();
        target.bindings.clear();
        target.rawBindings.clear();
        target.settings.clear();
        target.help.clear();
        parseText(buffer.str(), target);
        return true;
    }
    //!

/*!
    Setting

    !_method

    ----

    Looks up a setting from the parsed `[settings]` map by lowercase key,
    returning the provided fallback when missing or empty.
*/
    std::string setting(const std::string& name, const std::string& fallback)
    {
        ConfigData& data = configData();
        auto found = data.settings.find(toLower(name));
        if (found == data.settings.end() || found->second.empty())
        {
            return fallback;
        }
        return found->second;
    }
    //!
}

/*!
    Load Next To Executable

    !_method

    ----

    Loads keys.conf from the executable data directory, then local development
    locations, and falls back to built-in defaults.
*/
bool keys::loadNextToExecutable()
{
    installDefaults();

    std::string dataDir = executableDir();
#ifdef _WIN32
    dataDir += "\\data";
    std::string path = dataDir + "\\keys.conf";
#else
    dataDir += "/data";
    std::string path = dataDir + "/keys.conf";
#endif

    if (loadFile(path))
    {
        return true;
    }

#ifdef _WIN32
    if (loadFile("data\\keys.conf") || loadFile("config\\keys.conf"))
#else
    if (loadFile("data/keys.conf") || loadFile("config/keys.conf"))
#endif
    {
        return true;
    }

    ensureDirectory(dataDir);
    writeDefaultFile(path);
    return false;
}
//!

/*!
    Matches

    !_method

    ----

    Checks whether a translated key press satisfies the configured action.
*/
bool keys::matches(const std::string& action, const std::string& keyValue)
{
    ConfigData& data = configData();
    auto found = data.bindings.find(toLower(action));
    if (found == data.bindings.end())
    {
        return false;
    }

    std::string canonical = canonicalToken(keyValue);
    return std::find(found->second.begin(), found->second.end(), canonical) != found->second.end();
}
//!

/*!
    Is Repeat Key

    !_method

    ----

    Checks whether a key press is a configured repeat digit.
*/
bool keys::isRepeatKey(const std::string& keyValue)
{
    return matches("repeat.digit", keyValue);
}
//!

/*!
    Keys Only Prefix

    !_method

    ----

    Returns the configured help prefix for key-only filtering.
*/
std::string keys::keysOnlyPrefix()
{
    return setting("keys_prefix", ":");
}
//!

/*!
    Regex Prefix

    !_method

    ----

    Returns the configured help prefix for regular expression examples.
*/
std::string keys::regexPrefix()
{
    return setting("regex_prefix", "!");
}
//!

/*!
    Global Hotkey

    !_method

    ----

    Returns the configured global window toggle combination.
*/
keys::GlobalHotkey keys::globalHotkey()
{
    keys::GlobalHotkey result{"C", true, true, false};
    ConfigData& data = configData();
    auto found = data.rawBindings.find("global.toggle_window");
    if (found == data.rawBindings.end() || found->second.empty())
    {
        return result;
    }

    std::vector<std::string> parts = splitPlain(found->second.front(), '+');
    result.control = false;
    result.alt = false;
    result.shift = false;
    result.key.clear();

    for (const std::string& part : parts)
    {
        std::string lowerPart = toLower(part);
        if (lowerPart == "ctrl" || lowerPart == "control")
        {
            result.control = true;
        }
        else if (lowerPart == "alt")
        {
            result.alt = true;
        }
        else if (lowerPart == "shift")
        {
            result.shift = true;
        }
        else if (lowerPart == "enter")
        {
            result.key = "RETURN";
        }
        else if (lowerPart == "escape" || lowerPart == "esc")
        {
            result.key = "ESCAPE";
        }
        else
        {
            result.key = toUpper(lowerPart);
        }
    }

    return result;
}
//!

/*!
    Build Help Topics

    !_method

    ----

    Builds the configured help topics in display order.
*/
std::vector<HelpTopic> keys::buildHelpTopics()
{
    ConfigData& data = configData();
    std::vector<HelpEntry> entries;
    for (const HelpEntry& entry : data.help)
    {
        if (entry.sectionId != "regex")
        {
            entries.push_back(entry);
        }
    }
    std::stable_sort(entries.begin(), entries.end(), [](const HelpEntry& left, const HelpEntry& right)
    {
        if (left.order != right.order)
        {
            return left.order < right.order;
        }
        return left.sectionId < right.sectionId;
    });

    std::vector<HelpTopic> topics;
    for (const HelpEntry& entry : entries)
    {
        topics.push_back({entry.key, entry.description, entry.isHeader, entry.sectionId});
    }
    return topics;
}
//!

/*!
    Build Regex Help Topics

    !_method

    ----

    Builds the configured regular expression examples for help filtering.
*/
std::vector<HelpTopic> keys::buildRegexHelpTopics()
{
    ConfigData& data = configData();
    std::vector<HelpEntry> entries;
    for (const HelpEntry& entry : data.help)
    {
        if (entry.sectionId == "regex")
        {
            entries.push_back(entry);
        }
    }

    std::stable_sort(entries.begin(), entries.end(), [](const HelpEntry& left, const HelpEntry& right)
    {
        return left.order < right.order;
    });

    std::vector<HelpTopic> topics;
    for (const HelpEntry& entry : entries)
    {
        topics.push_back({entry.key, entry.description, entry.isHeader, entry.sectionId});
    }
    return topics;
}
//!
