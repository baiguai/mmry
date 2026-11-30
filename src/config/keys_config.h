#pragma once

#include <string>
#include <vector>

struct HelpTopic;

namespace keys
{
    struct GlobalHotkey
    {
        std::string key;
        bool control{false};
        bool alt{false};
        bool shift{false};
    };

    bool loadNextToExecutable();
    bool matches(const std::string& action, const std::string& keyValue);
    bool isRepeatKey(const std::string& keyValue);
    std::string keysOnlyPrefix();
    std::string regexPrefix();
    GlobalHotkey globalHotkey();
    std::vector<HelpTopic> buildHelpTopics();
    std::vector<HelpTopic> buildRegexHelpTopics();
}
