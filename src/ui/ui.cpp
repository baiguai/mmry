#include "../clipboard_manager.h"

namespace
{
    std::string trimDialogText(const std::string& text, int maxLength)
    {
        size_t limit { static_cast<size_t>(std::max(4, maxLength)) };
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

    std::vector<std::string> buildBookmarkDisplayLines(const std::vector<BookmarkEntry>& entries, int maxContentLength)
    {
        std::vector<std::string> lines;
        lines.reserve(entries.size());
        size_t textLimit { static_cast<size_t>(std::max(4, maxContentLength - 2)) };

        for (const auto& entry : entries)
        {
            std::string text { entry.display };
            for (char& c : text)
            {
                if (c == '\n' || c == '\r')
                {
                    c = ' ';
                }
            }
            if (text.length() > textLimit)
            {
                text = smartTrim(text, textLimit);
            }
            lines.push_back((entry.isGroup ? "/ " : "  ") + text);
        }

        return lines;
    }
}

// Linux UI Methods
// !@!
#ifdef __linux__
    void ClipboardManager::drawConsole()
    {
        if (!visible) return;
        
        // Clear window with theme background
        XSetWindowBackground(display, window, config.backgroundColor);
        XClearWindow(display, window);
        
        // Build console draw data
        ConsoleDrawData data;
        data.filterMode = filterMode;
        data.filterText = filterText;
        data.commandMode = commandMode;
        data.commandText = commandText;
        data.themeSelectMode = cmd_themeSelectMode;
        data.configSelectMode = cmd_configSelectMode;
        
        if (cmd_themeSelectMode)
        {
            data.themeItems = availableThemes;
            data.selectedTheme = selectedTheme;
            data.themeScrollOffset = themeSelectScrollOffset;
        }
        if (cmd_configSelectMode)
        {
            data.configItems = availableConfigs;
            data.selectedConfig = selectedConfig;
            data.configScrollOffset = configSelectScrollOffset;
        }
        
        data.startY = 20;
        data.windowWidth = windowWidth;
        data.windowHeight = windowHeight;
        data.lineHeight = LINE_HEIGHT;
        data.clipListWidth = clipListWidth;
        data.bgColor = config.backgroundColor;
        data.textColor = config.textColor;
        data.selColor = config.selectionColor;
        data.selTextColor = config.selectionTextColor;
        
        // Build clip display lines
        if (!cmd_themeSelectMode && !cmd_configSelectMode)
        {
            size_t displayCount = filterMode ? filteredItems.size() : items.size();
            data.totalClipCount = displayCount;
            data.selectedItem = selectedItem;
            data.clipScrollOffset = consoleScrollOffset;
            
            int availableHeight = windowHeight - data.startY - 10;
            const int SCROLL_INDICATOR_HEIGHT = 15;
            
            if (static_cast<int>(displayCount) > (availableHeight / LINE_HEIGHT))
            {
                availableHeight -= SCROLL_INDICATOR_HEIGHT;
            }
            
            int maxItems = availableHeight / LINE_HEIGHT;
            if (maxItems > 0) maxItems += 1;
            if (maxItems < 1) maxItems = 1;
            
            size_t endIdx = std::min(consoleScrollOffset + maxItems, displayCount);
            
            for (size_t i = consoleScrollOffset; i < endIdx; ++i)
            {
                size_t actualIndex = filterMode ? filteredItems[i] : i;
                const auto& item = items[actualIndex];
                
                std::string line;
                if (i == selectedItem)
                {
                    line = "> ";
                }
                else
                {
                    line = "  ";
                }
                
                if (config.verboseMode)
                {
                    auto time_t = std::chrono::system_clock::to_time_t(item.timestamp);
                    auto tm = *std::localtime(&time_t);
                    
                    std::ostringstream timeStream;
                    timeStream << std::put_time(&tm, "%H:%M:%S");
                    
                    size_t lineCount = 1;
                    for (char c : item.content)
                    {
                        if (c == '\n') lineCount++;
                    }
                    
                    line += timeStream.str() + " | " + std::to_string(lineCount) + " lines | ";
                    
                    std::string content = item.content;
                    int maxContentLength = calculateMaxContentLength(clipListWidth, true);
                    if (static_cast<int>(content.length()) > maxContentLength)
                    {
                        content = smartTrim(content, maxContentLength);
                    }
                    
                    for (char& c : content)
                    {
                        if (c == '\n' || c == '\r') c = ' ';
                    }
                    
                    line += content;
                }
                else
                {
                    size_t lineCount = 1;
                    for (char c : item.content)
                    {
                        if (c == '\n') lineCount++;
                    }
                    
                    std::string content = item.content;
                    int maxContentLength = calculateMaxContentLength(clipListWidth, false);
                    if (static_cast<int>(content.length()) > maxContentLength)
                    {
                        content = smartTrim(content, maxContentLength);
                    }
                    
                    for (char& c : content)
                    {
                        if (c == '\n' || c == '\r') c = ' ';
                    }
                    
                    line += content;
                    
                    if (lineCount > 1)
                    {
                        line += " (" + std::to_string(lineCount) + " lines)";
                    }
                }
                
                data.clipLines.push_back(line);
            }
        }
        
        ::drawConsole(display, window, gc, data);
        
        // Draw dialogs if visible
        if (addToBookmarkDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 400, 300);
            int maxChars { calculateDialogContentLength(dims) };
            auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
            std::vector<std::string> displayedEntries { buildBookmarkDisplayLines(entries, maxChars) };

            if (!displayedEntries.empty() && selectedAddBookmarkGroup >= displayedEntries.size())
            {
                selectedAddBookmarkGroup = displayedEntries.size() - 1;
            }

            std::string pathDisplay { trimDialogText(addBookmarkCurrentPath, maxChars - 7) };
            std::string nameDisplay { trimDialogText(addBookmarkNameInput, maxChars - 2) };
            std::string filterDisplay { trimDialogText(filterAddBookmarksText, maxChars - 9) };

            drawAddToBookmarkDialog(display, window, gc, font, dims,
                                   pathDisplay, displayedEntries,
                                   selectedAddBookmarkGroup, addBookmarkScrollOffset,
                                  filterAddBookmarksMode || !filterAddBookmarksText.empty(),
                                  filterAddBookmarksMode, filterDisplay,
                                  addBookmarkNameMode, nameDisplay,
                                   config.backgroundColor, config.textColor, config.selectionColor, config.borderColor);
        }
        if (viewBookmarksDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 500);
            int maxChars { calculateDialogContentLength(dims) };
            std::string pathDisplay { trimDialogText(viewBookmarkCurrentPath, maxChars - 12) };
            std::string title { "Bookmarks: /" + pathDisplay };
            auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
            std::vector<std::string> items { buildBookmarkDisplayLines(entries, maxChars) };

            if (!items.empty() && selectedViewBookmarkGroup >= items.size())
            {
                selectedViewBookmarkGroup = items.size() - 1;
            }

            std::string filterDisplay { trimDialogText(filterBookmarksText, maxChars - 9) };

            drawViewBookmarksDialog(display, window, gc, font, dims,
                                  title, items, selectedViewBookmarkGroup, viewBookmarksScrollOffset,
                                  filterBookmarksMode, filterDisplay, LINE_HEIGHT,
                                  "No groups or bookmarks in this folder",
                                  config.backgroundColor, config.textColor, config.selectionColor, config.borderColor);
        }
        if (pinnedDialogVisible)
        {
            auto sortedItems = getSortedPinnedItems(config.pinnedFile);
            std::vector<std::pair<long long, std::string>> displayItems;
            for (const auto& line : sortedItems)
            {
                size_t pos = line.find('|');
                if (pos != std::string::npos && pos > 0)
                {
                    std::string timestampStr = line.substr(0, pos);
                    std::string content = line.substr(pos + 1);
                    try
                    {
                        std::string decryptedContent = decrypt(content, config);
                        long long timestamp = std::stoll(timestampStr);
                        displayItems.push_back({timestamp, decryptedContent});
                    }
                    catch (...)
                    {
                        try
                        {
                            long long timestamp = std::stoll(timestampStr);
                            displayItems.push_back({timestamp, content});
                        }
                        catch (...)
                        {
                            long long timestamp = std::chrono::system_clock::now().time_since_epoch().count();
                            displayItems.push_back({timestamp, content});
                        }
                    }
                }
            }
            int numItems = displayItems.empty() ? 1 : displayItems.size();
            int preferredHeight = (numItems * LINE_HEIGHT) + 80;
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, windowWidth - 40, preferredHeight);
            int maxContentLength = calculateDialogContentLength(dims);
            for (auto& entry : displayItems)
            {
                if (static_cast<int>(entry.second.length()) > maxContentLength)
                {
                    entry.second = smartTrim(entry.second, maxContentLength);
                }
                for (char& c : entry.second)
                {
                    if (c == '\n' || c == '\r') c = ' ';
                }
            }

            drawPinnedDialog(display, window, gc, font, displayItems, dims,
                             selectedViewPinnedItem, viewPinnedScrollOffset, m_maxVisiblePinnedItems,
                             config.backgroundColor, config.textColor, config.selectionColor, config.borderColor, LINE_HEIGHT);
        }
        if (helpDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 500);

            drawHelpDialog(display, window, gc, dims,
                           helpFilterMode, helpFilterText, helpDialogScrollOffset,
                           config.backgroundColor, config.textColor, config.borderColor);
        }
        if (editDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 400);

            drawEditDialog(display, window, gc, font, dims,
                           editDialogInput, editDialogCursorLine, editDialogCursorPos,
                           editDialogScrollOffset,
                           config.backgroundColor, config.textColor, config.borderColor);
        }
    }
#endif
// End Linux UI Methods

// Wayland UI Methods
// End Wayland UI Methods


// Windows UI Methods
#ifdef _WIN32
    void ClipboardManager::drawConsole()
    {
        if (!visible) return;
        
        HDC hdc = GetDC(hwnd);
        if (!hdc) return;
        
        // Set up font and colors
        HFONT hFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Consolas");
        HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
        
        // Clear window with theme background
        RECT clientRect;
        GetClientRect(hwnd, &clientRect);
        
        HBRUSH hBgBrush = CreateSolidBrush(config.backgroundColor);
        FillRect(hdc, &clientRect, hBgBrush);
        DeleteObject(hBgBrush);
        
        SetTextColor(hdc, config.textColor);
        SetBkMode(hdc, TRANSPARENT);
        
        // Build console draw data
        ConsoleDrawData data;
        data.filterMode = filterMode;
        data.filterText = filterText;
        data.commandMode = commandMode;
        data.commandText = commandText;
        data.themeSelectMode = cmd_themeSelectMode;
        data.configSelectMode = cmd_configSelectMode;
        
        if (cmd_themeSelectMode)
        {
            data.themeItems = availableThemes;
            data.selectedTheme = selectedTheme;
            data.themeScrollOffset = themeSelectScrollOffset;
        }
        if (cmd_configSelectMode)
        {
            data.configItems = availableConfigs;
            data.selectedConfig = selectedConfig;
            data.configScrollOffset = configSelectScrollOffset;
        }
        
        data.startY = 20;
        data.windowWidth = windowWidth;
        data.windowHeight = windowHeight;
        data.lineHeight = LINE_HEIGHT;
        data.clipListWidth = clipListWidth;
        data.bgColor = config.backgroundColor;
        data.textColor = config.textColor;
        data.selColor = config.selectionColor;
        data.selTextColor = config.selectionTextColor;
        
        // Build clip display lines
        if (!cmd_themeSelectMode && !cmd_configSelectMode)
        {
            size_t displayCount = filterMode ? filteredItems.size() : items.size();
            data.totalClipCount = displayCount;
            data.selectedItem = selectedItem;
            data.clipScrollOffset = consoleScrollOffset;
            
            int availableHeight = windowHeight - data.startY - 10;
            const int SCROLL_INDICATOR_HEIGHT = 15;
            
            if (static_cast<int>(displayCount) > (availableHeight / LINE_HEIGHT))
            {
                availableHeight -= SCROLL_INDICATOR_HEIGHT;
            }
            
            int maxItems = availableHeight / LINE_HEIGHT;
            if (maxItems > 0) maxItems += 1;
            if (maxItems < 1) maxItems = 1;
            
            size_t endIdx = std::min(consoleScrollOffset + maxItems, displayCount);
            
            for (size_t i = consoleScrollOffset; i < endIdx; ++i)
            {
                size_t actualIndex = filterMode ? filteredItems[i] : i;
                const auto& item = items[actualIndex];
                
                std::string line;
                if (i == selectedItem)
                {
                    line = "> ";
                }
                else
                {
                    line = "  ";
                }
                
                if (config.verboseMode)
                {
                    auto time_t = std::chrono::system_clock::to_time_t(item.timestamp);
                    auto tm = *std::localtime(&time_t);
                    
                    std::ostringstream timeStream;
                    timeStream << std::put_time(&tm, "%H:%M:%S");
                    
                    size_t lineCount = 1;
                    for (char c : item.content)
                    {
                        if (c == '\n') lineCount++;
                    }
                    
                    line += timeStream.str() + " | " + std::to_string(lineCount) + " lines | ";
                    
                    std::string content = item.content;
                    int maxContentLength = calculateMaxContentLength(clipListWidth, true);
                    if (static_cast<int>(content.length()) > maxContentLength)
                    {
                        content = smartTrim(content, maxContentLength);
                    }
                    
                    for (char& c : content)
                    {
                        if (c == '\n' || c == '\r') c = ' ';
                    }
                    
                    line += content;
                }
                else
                {
                    size_t lineCount = 1;
                    for (char c : item.content)
                    {
                        if (c == '\n') lineCount++;
                    }
                    
                    std::string content = item.content;
                    int maxContentLength = calculateMaxContentLength(clipListWidth, false);
                    if (static_cast<int>(content.length()) > maxContentLength)
                    {
                        content = smartTrim(content, maxContentLength);
                    }
                    
                    for (char& c : content)
                    {
                        if (c == '\n' || c == '\r') c = ' ';
                    }
                    
                    line += content;
                    
                    if (lineCount > 1)
                    {
                        line += " (" + std::to_string(lineCount) + " lines)";
                    }
                }
                
                data.clipLines.push_back(line);
            }
        }
        
        ::drawConsole(hdc, data, WIN_SEL_RECT_HEIGHT, WIN_SEL_RECT_OFFSET_Y);
        
        // Draw dialogs if visible
        if (addToBookmarkDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 400, 300);
            int maxChars { calculateDialogContentLength(dims) };
            auto entries { getBookmarkEntries(addBookmarkCurrentPath, filterAddBookmarksText) };
            std::vector<std::string> displayedEntries { buildBookmarkDisplayLines(entries, maxChars) };

            if (!displayedEntries.empty() && selectedAddBookmarkGroup >= displayedEntries.size())
            {
                selectedAddBookmarkGroup = displayedEntries.size() - 1;
            }

            std::string pathDisplay { trimDialogText(addBookmarkCurrentPath, maxChars - 7) };
            std::string nameDisplay { trimDialogText(addBookmarkNameInput, maxChars - 2) };
            std::string filterDisplay { trimDialogText(filterAddBookmarksText, maxChars - 9) };

            drawAddToBookmarkDialog(hdc, dims,
                                   pathDisplay, displayedEntries,
                                   selectedAddBookmarkGroup, addBookmarkScrollOffset,
                                  filterAddBookmarksMode || !filterAddBookmarksText.empty(),
                                  filterAddBookmarksMode, filterDisplay,
                                  addBookmarkNameMode, nameDisplay,
                                   config.backgroundColor, config.textColor, config.selectionColor, config.borderColor,
                                   WIN_SEL_RECT_HEIGHT, WIN_SEL_RECT_OFFSET_Y);
        }

        if (viewBookmarksDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 500);
            int maxChars { calculateDialogContentLength(dims) };
            std::string pathDisplay { trimDialogText(viewBookmarkCurrentPath, maxChars - 12) };
            std::string title { "Bookmarks: /" + pathDisplay };
            auto entries { getBookmarkEntries(viewBookmarkCurrentPath, filterBookmarksMode ? filterBookmarksText : "") };
            std::vector<std::string> items { buildBookmarkDisplayLines(entries, maxChars) };

            if (!items.empty() && selectedViewBookmarkGroup >= items.size())
            {
                selectedViewBookmarkGroup = items.size() - 1;
            }

            std::string filterDisplay { trimDialogText(filterBookmarksText, maxChars - 9) };

            drawViewBookmarksDialog(hdc, dims,
                                  title, items, selectedViewBookmarkGroup, viewBookmarksScrollOffset,
                                  filterBookmarksMode, filterDisplay, LINE_HEIGHT,
                                  "No groups or bookmarks in this folder",
                                  config.backgroundColor, config.textColor, config.selectionColor, config.borderColor,
                                  WIN_SEL_RECT_HEIGHT, WIN_SEL_RECT_OFFSET_Y);
        }

        if (pinnedDialogVisible)
        {
            auto sortedItems = getSortedPinnedItems(config.pinnedFile);
            std::vector<std::pair<long long, std::string>> displayItems;
            for (const auto& line : sortedItems)
            {
                size_t pos = line.find('|');
                if (pos != std::string::npos && pos > 0)
                {
                    std::string timestampStr = line.substr(0, pos);
                    std::string content = line.substr(pos + 1);
                    try
                    {
                        std::string decryptedContent = decrypt(content, config);
                        long long timestamp = std::stoll(timestampStr);
                        displayItems.push_back({timestamp, decryptedContent});
                    }
                    catch (...)
                    {
                        try
                        {
                            long long timestamp = std::stoll(timestampStr);
                            displayItems.push_back({timestamp, content});
                        }
                        catch (...)
                        {
                            long long timestamp = std::chrono::system_clock::now().time_since_epoch().count();
                            displayItems.push_back({timestamp, content});
                        }
                    }
                }
            }
            int numItems = displayItems.empty() ? 1 : displayItems.size();
            int preferredHeight = (numItems * LINE_HEIGHT) + 80;
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, windowWidth - 40, preferredHeight);
            int maxContentLength = calculateDialogContentLength(dims);
            for (auto& entry : displayItems)
            {
                if (static_cast<int>(entry.second.length()) > maxContentLength)
                {
                    entry.second = smartTrim(entry.second, maxContentLength);
                }
                for (char& c : entry.second)
                {
                    if (c == '\n' || c == '\r') c = ' ';
                }
            }

            drawPinnedDialog(hdc, displayItems, dims,
                             selectedViewPinnedItem, viewPinnedScrollOffset, m_maxVisiblePinnedItems,
                             config.backgroundColor, config.textColor, config.selectionColor, config.borderColor,
                             LINE_HEIGHT, WIN_SEL_RECT_HEIGHT, WIN_SEL_RECT_OFFSET_Y);
        }

        if (helpDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 500);

            drawHelpDialog(hdc, dims,
                           helpFilterMode, helpFilterText, helpDialogScrollOffset,
                           config.backgroundColor, config.textColor, config.borderColor);
        }

        if (editDialogVisible)
        {
            DialogDimensions dims = calculateDialogDimensions(windowWidth, windowHeight, 600, 400);

            drawEditDialog(hdc, dims,
                           editDialogInput, editDialogCursorLine, editDialogCursorPos,
                           editDialogScrollOffset,
                           config.backgroundColor, config.textColor, config.borderColor);
        }

        // Cleanup
        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
        ReleaseDC(hwnd, hdc);
    }
#endif
// End Windows UI Methods


// MacOs UI Methods
#ifdef __APPLE__
#endif
// End MacOs UI Methods
