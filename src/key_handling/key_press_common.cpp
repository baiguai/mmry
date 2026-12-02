#include "../clipboard/clipboard_manager.h"

#ifdef __linux__
/*!
    Handle Key Press

    !_method

    ----

    Linux X11 entry point for keyboard input. Receives the raw XEvent and
    delegates to `handleKeyPressCommon` so key routing logic is shared with
    Windows.
*/
    void ClipboardManager::handleKeyPress(XEvent* event)
    {
        handleKeyPressCommon(event);
    }
    //!
#endif

/*!
    Handle Key Press Common

    !_method

    ----

    Central key dispatcher. Translates platform key events via `translateKey`,
    checks for quit/escape/repeat, then routes input by active mode/dialog
    priority (help, edit, bookmarks, pinned, add-bookmark, filter, command,
    theme/config pickers, main list). It also handles text input and mode-
    specific navigation semantics.
*/
    void ClipboardManager::handleKeyPressCommon(void* eventPtr)
    {
        std::string key_value = translateKey(eventPtr);
        auto pressed = [&](const std::string& action)
        {
            return keys::matches(action, key_value);
        };

#ifdef __linux__
        XEvent* event = (XEvent*)eventPtr;
        XKeyEvent* keyEvent = (XKeyEvent*)event;
        KeySym keysym;
        {
            char buf[10];
            XLookupString(keyEvent, buf, sizeof(buf), &keysym, nullptr);
        }
#endif
#ifdef _WIN32
        MSG* msg = (MSG*)eventPtr;
#endif
        if (pressed("app.quit"))
        {
            // Shift+Q quits application even from dialog
            std::cout << "Quitting MMRY...\n";
            running = false; // Let main loop exit naturally to avoid deadlock
        }

        //---- General Escape --------------------------------------------------
        if (pressed("app.escape"))
        {
            if (key_global_escape()) return;
        }
        //----------------------------------------------------------------------


        //---- Repeat Tracking -------------------------------------------------
        if (keys::isRepeatKey(key_value) && key_value.size() == 1 && std::isdigit(static_cast<unsigned char>(key_value[0])))
        {
            pendingRepeatCount = key_value[0] - '0';
        }
        //----------------------------------------------------------------------


        //---- Help Dialog -----------------------------------------------------
        if (helpDialogVisible)
        {
            if (pressed("app.escape"))
            {
                if (helpFilterMode)
                {
                    helpFilterMode = false;
                    helpFilterText.clear();
                    drawConsole();
                    return;
                }
                if (key_help_hide()) return;
            }

            if (helpFilterMode)
            {
                if (pressed("edit.backspace"))
                {
                    if (!helpFilterText.empty())
                    {
                        helpFilterText.pop_back();
                        helpDialogScrollOffset = 0;
                        drawConsole();
                    }
                    return;
                }
                if (pressed("filter.down"))
                {
                    helpFilterMode = false;
                    updateHelpDialogScrollOffset(1);
                    drawConsole();
                    return;
                }
                if (pressed("filter.up"))
                {
                    helpFilterMode = false;
                    updateHelpDialogScrollOffset(-1);
                    drawConsole();
                    return;
                }
                if (pressed("help.ignore_navigation"))
                {
                    return;
                }
#ifdef _WIN32
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0)
                {
                    helpFilterText += typedChar;
                    helpDialogScrollOffset = 0;
                    drawConsole();
                }
#else
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                if (count > 0)
                {
                    helpFilterText += std::string(buffer, count);
                    helpDialogScrollOffset = 0;
                    drawConsole();
                }
#endif
                return;
            }

            if (pressed("main.filter"))
            {
                helpFilterMode = true;
                helpFilterText.clear();
                drawConsole();
                return;
            }

            if (pressed("main.help"))
            {
                if (key_help_hide()) return;
            }

            if (pressed("nav.down"))
            {
                if (key_help_scroll_down()) return;
            }

            if (pressed("nav.up"))
            {
                if (key_help_scroll_up()) return;
            }

            if (pressed("nav.top"))
            {
                if (key_help_scroll_top()) return;
            }

            return;
        }

        //---- Edit Dialog -----------------------------------------------------
        if (editDialogVisible)
        {
            if (pressed("app.escape"))
            {
                if (key_edit_escape()) return;
            }

            if (pressed("edit.save"))
            {
                if (key_edit_save()) return;
            }

            if (pressed("edit.word_left"))
            {
                moveCursorWordLeft();
                drawConsole();
                return;
            }

            if (pressed("edit.word_right"))
            {
                moveCursorWordRight();
                drawConsole();
                return;
            }

            if (pressed("edit.newline"))
            {
                if (key_edit_add_newline()) return;
            }

            if (pressed("edit.backspace"))
            {
                if (key_edit_backspace()) return;
            }

            if (pressed("edit.delete"))
            {
                if (key_edit_delete()) return;
            }

            if (pressed("edit.cursor_up"))
            {
                if (key_edit_cursor_up()) return;
            }

            if (pressed("edit.cursor_down"))
            {
                if (key_edit_cursor_down()) return;
            }

            if (pressed("edit.cursor_left"))
            {
                if (key_edit_cursor_left()) return;
            }

            if (pressed("edit.cursor_right"))
            {
                if (key_edit_cursor_right()) return;
            }

            if (pressed("edit.home"))
            {
                if (key_edit_home()) return;
            }

            if (pressed("edit.end"))
            {
                if (key_edit_end()) return;
            }

            // Text input
#ifdef _WIN32
            char typedChar = getCharFromMsg(msg);
            if (typedChar != 0 && typedChar != '\r' && typedChar != '\n') // Ignore enter key here as it is handled by CTRL+ENTER
            {
                key_edit_add_char(typedChar);
                return;
            }
#else
            char buffer[10];
            int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
            if (count > 0 && buffer[0] != '\r' && buffer[0] != '\n') // Ignore enter key here as it is handled by CTRL+ENTER
            {
                key_edit_add_char(buffer[0]);
                return;
            }
#endif
            return;
        }

        // ---------------------------------------------------------------------


        // Accessing bookmarked clips
        //
        if (viewBookmarksDialogVisible)
        {
            if (pressed("main.marks"))
            {
                if (key_marks_show()) return;
            }

            if (filterBookmarksMode)
            {
                if (pressed("nav.activate"))
                {
                    if (key_marks_activate()) return;
                }
                if (pressed("app.escape"))
                {
                    filterBookmarksMode = false;
                    filterBookmarksText.clear();
                    updateScrollOffset();
                    drawConsole();
                    return;
                }
                if (pressed("nav.down"))
                {
                    if (key_marks_down()) return;
                }
                if (pressed("nav.up"))
                {
                    if (key_marks_up()) return;
                }
                if (pressed("nav.top"))
                {
                    if (key_marks_top()) return;
                }
                if (pressed("nav.bottom"))
                {
                    if (key_marks_bottom()) return;
                }
                if (pressed("edit.backspace"))
                {
                    if (!filterBookmarksText.empty())
                    {
                        filterBookmarksText.pop_back();
                        updateScrollOffset();
                        drawConsole();
                    }
                    return;
                }
#ifdef _WIN32
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0 && typedChar != '\r' && typedChar != '\n')
                {
                    if (!(filterBookmarksText.empty() && pressed("main.filter")))
                    {
                        filterBookmarksText += typedChar;
                        updateScrollOffset();
                        drawConsole();
                    }
                }
#else
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                if (count > 0 && buffer[0] != '\r' && buffer[0] != '\n')
                {
                    if (!(filterBookmarksText.empty() && pressed("main.filter")))
                    {
                        filterBookmarksText += std::string(buffer, count);
                        updateScrollOffset();
                        drawConsole();
                    }
                }
#endif
                return;
            }

            if (pressed("main.filter"))
            {
                filterBookmarksMode = true;
                filterBookmarksText.clear();
                drawConsole();
                return;
            }
            if (pressed("nav.down"))
            {
                if (key_marks_down()) return;
            }
            if (pressed("nav.up"))
            {
                if (key_marks_up()) return;
            }
            if (pressed("nav.top"))
            {
                if (key_marks_top()) return;
            }
            if (pressed("nav.bottom"))
            {
                if (key_marks_bottom()) return;
            }
            if (pressed("nav.delete"))
            {
                if (key_marks_delete()) return;
            }
            if (pressed("nav.activate"))
            {
                if (key_marks_activate()) return;
            }
            if (pressed("nav.enter_group"))
            {
                if (key_marks_enter_group()) return;
            }
            if (pressed("nav.parent_group"))
            {
                if (key_marks_parent_group()) return;
            }
            return;
        }


        // Accessing pinned clips
        //
        if (pinnedDialogVisible)
        {
            if (pressed("nav.down"))
            {
                if (key_pin_down()) return;
            }

            if (pressed("nav.up"))
            {
                if (key_pin_up()) return;
            }

            if (pressed("nav.top"))
            {
                if (key_pin_top()) return;
            }

            if (pressed("nav.bottom"))
            {
                if (key_pin_bottom()) return;
            }

            if (pressed("nav.delete"))
            {
                if (key_pin_delete()) return;
            }

            if (pressed("nav.activate"))
            {
                if (key_pin_copy()) return;
            }

            return;
        }


        // Adding the current clip to a bookmark group
        //
        if (addToBookmarkDialogVisible)
        {
            if (addBookmarkNameMode)
            {
                if (pressed("marks.create_group"))
                {
                    if (key_addmarks_create_group()) return;
                }
                if (pressed("edit.backspace"))
                {
                    if (key_addmarks_name_back()) return;
                }
#ifdef _WIN32
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0 && typedChar != '\r' && typedChar != '\n')
                {
                    key_addmarks_name_add_char(typedChar);
                }
#else
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                for (int i = 0; i < count; ++i)
                {
                    if (buffer[i] != '\r' && buffer[i] != '\n')
                    {
                        key_addmarks_name_add_char(buffer[i]);
                    }
                }
#endif
                return;
            }

            // Add to bookmark dialog is visible - handle dialog-specific keys
            if (filterAddBookmarksMode)
            {
                if (pressed("marks.filter_activate"))
                {
                    if (key_addmarks_filter_activate()) return;
                }
                if (pressed("app.escape"))
                {
                    filterAddBookmarksMode = false;
                    filterAddBookmarksText.clear();
                    drawConsole();
                    return;
                }
                if (pressed("edit.backspace"))
                {
                    if (!filterAddBookmarksText.empty())
                    {
                        filterAddBookmarksText.pop_back();
                        drawConsole();
                    }
                    return;
                }
                // Text input for filter
#ifdef _WIN32
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0)
                {
                    filterAddBookmarksText += typedChar;
                    drawConsole();
                }
#else
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                if (count > 0)
                {
                    filterAddBookmarksText += std::string(buffer, count);
                    drawConsole();
                }
#endif
                return;
            }

            if (pressed("main.filter"))
            {
                filterAddBookmarksMode = true;
                drawConsole();
                return;
            }

            if (pressed("marks.name"))
            {
                if (key_addmarks_name_start()) return;
            }

            if (pressed("nav.delete"))
            {
                if (key_addmarks_delete()) return;
            }

            if (pressed("nav.activate"))
            {
                if (key_addmarks_add()) return;
            }

            if (pressed("nav.down"))
            {
                if (key_addmarks_down()) return;
            }

            if (pressed("nav.up"))
            {
                if (key_addmarks_up()) return;
            }

            if (pressed("nav.top"))
            {
                if (key_addmarks_top()) return;
            }

            if (pressed("nav.bottom"))
            {
                if (key_addmarks_bottom()) return;
            }

            if (pressed("nav.enter_group"))
            {
                if (key_addmarks_enter_group()) return;
            }

            if (pressed("nav.parent_group"))
            {
                if (key_addmarks_parent_group()) return;
            }

            return;
        }


        // Filter mode
        //
        if (filterMode)
        {
            if (pressed("edit.backspace"))
            {
                // Remove last character from filter
                if (!filterText.empty())
                {
                    filterText.pop_back();
                    if (filterText.empty() || filterText[0] != keys::regexPrefix()[0])
                    {
                        updateFilteredItems();
                        selectedItem = 0;
                    }
                    else
                    {
                        regexSubmitted = false;
                    }
                    drawConsole();
                }
                return;
            }

            if (pressed("filter.delete"))
            {
                if (key_filter_delete()) return;
            }

            if (pressed("filter.activate"))
            {
                if (!filterText.empty() && filterText[0] == keys::regexPrefix()[0])
                {
                    if (!regexSubmitted)
                    {
                        // First Enter: execute the regex search
                        updateFilteredItems();
                        regexSubmitted = true;
                        drawConsole();
                        return;
                    }
                    // Second Enter: copy the selected item
                    if (key_filter_copy()) return;
                }
                if (key_filter_copy()) return;
            }

            if (pressed("filter.down"))
            {
                if (key_filter_down()) return;
            }

            if (pressed("filter.up"))
            {
                if (key_filter_up()) return;
            }

            
            // Free Text
#ifdef _WIN32
                // Handle character input from WM_KEYDOWN
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0)
                {
                    // Don't add the triggering '/' as the first character
                    if (filterText.empty() && pressed("main.filter"))
                    {
                        // do nothing
                    }
                    else
                    {
                        filterText += typedChar;
                        if (filterText[0] != keys::regexPrefix()[0])
                        {
                            updateFilteredItems();
                            selectedItem = 0;
                        }
                        else
                        {
                            regexSubmitted = false;
                        }
                        drawConsole();
                    }
                }
#else
                // Original Linux part
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                filterText += std::string(buffer, count);
                if (filterText[0] != keys::regexPrefix()[0])
                {
                    updateFilteredItems();
                    selectedItem = 0;
                }
                else
                {
                    regexSubmitted = false;
                }
                drawConsole();
#endif
            // End Free Text

            return;
        }

        // Command mode
        //
        if (commandMode)
        {
            if (pressed("edit.backspace"))
            {
                if (!commandText.empty()) {
                    commandText.pop_back();
                    drawConsole();
                }
                return;
            }

            if (pressed("command.activate"))
            {
                if (key_command_execute()) return;
            }

            if (pressed("command.down"))
            {
                if (key_command_down()) return;
            }

            if (pressed("command.up"))
            {
                if (key_command_up()) return;
            }

            if (pressed("command.detect"))
            {
                if (key_command_detect()) return;
            }

            // Free Text
#ifdef _WIN32
                // Handle character input from WM_KEYDOWN
                char typedChar = getCharFromMsg(msg);
                if (typedChar != 0)
                {
                    // Don't add the triggering ':' as the first character
                    if (commandText.empty() && pressed("main.command"))
                    {
                        // do nothing
                    }
                    else
                    {
                        commandText += typedChar;
                        drawConsole();
                    }
                }
#else
                // Original Linux part
                char buffer[10];
                int count = XLookupString(keyEvent, buffer, sizeof(buffer), nullptr, nullptr);
                commandText += std::string(buffer, count);
                drawConsole();
#endif
            // End Free Text

            return;
        }

        // Theme selection mode
        //
        if (cmd_themeSelectMode)
        {
            if (pressed("app.escape"))
            {
                if (key_theme_cancel()) return;
            }

            if (pressed("theme.apply"))
            {
                if (key_theme_apply()) return;
            }

            if (pressed("nav.down"))
            {
                if (key_theme_down()) return;
            }

            if (pressed("nav.up"))
            {
                if (key_theme_up()) return;
            }

            if (pressed("nav.top"))
            {
                if (key_theme_top()) return;
            }

            if (pressed("nav.bottom"))
            {
                if (key_theme_bottom()) return;
            }

            return;
        }

        // Config selection mode
        //
        if (cmd_configSelectMode)
        {
            if (pressed("app.escape"))
            {
                if (key_config_cancel()) return;
            }

            if (pressed("config.apply"))
            {
                if (key_config_select()) return;
            }

            if (pressed("nav.down"))
            {
                if (key_config_down()) return;
            }

            if (pressed("nav.up"))
            {
                if (key_config_up()) return;
            }

            if (pressed("nav.top"))
            {
                if (key_config_top()) return;
            }

            if (pressed("nav.bottom"))
            {
                if (key_config_bottom()) return;
            }

            return;
        }


        // General keys - main clips list
        //
        int count = pendingRepeatCount > 0 ? pendingRepeatCount : 1;
        bool doReturn { false };


        if (pressed("nav.down"))
        {
            doReturn = false;
            std::cout << "count: " << count << "\n";
            for (int i = 0; i < count; i++)
            {
                if (key_main_down()) doReturn = true;
            }
            if (doReturn)
            {
                pendingRepeatCount = 0;
                return;
            }
        }

        if (pressed("nav.up"))
        {
            doReturn = false;
            for (int i = 0; i < count; i++)
            {
                if (key_main_up()) doReturn = true;
            }
            if (doReturn)
            {
                pendingRepeatCount = 0;
                return;
            }
        }

        if (pressed("nav.top"))
        {
            if (key_main_top()) return;
        }

        if (pressed("nav.bottom"))
        {
            if (key_main_bottom()) return;
        }

        if (pressed("nav.delete"))
        {
            if (key_main_delete()) return;
        }

        if (pressed("main.filter"))
        {
            if (key_main_filter_start()) return;
        }

        if (pressed("main.command"))
        {
            if (key_main_command_start()) return;
        }

        if (pressed("main.copy"))
        {
            if (key_main_copy()) return;
        }

        if (pressed("main.addclip"))
        {
            if (key_main_addclip_start()) return;
        }

        if (pressed("main.help"))
        {
            if (key_main_help_start()) return;
        }

        if (pressed("main.marks"))
        {
            if (key_main_accessmarks_start()) return;
        }

        if (pressed("main.pin"))
        {
            if (key_main_pin_clip()) return;
        }

        if (pressed("main.edit"))
        {
            if (key_main_edit_start()) return;
        }

        // Pinned clips dialog
        if (pressed("main.pins"))
        {
            if (key_main_pins_start()) return;
        }
    }
//!
