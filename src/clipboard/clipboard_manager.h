#ifndef CLIPBOARD_MANAGER_H
#define CLIPBOARD_MANAGER_H

#include "../main.h"
#include "../key_translation/key_translation.h"
#include "../config/keys_config.h"
#include "../help/help.h"
#include "../ui/ui.h"
#include "../config/config.h"
#include "../utils/utils.h"

// Global X11 state shared by main.cpp and key_handling.cpp
#ifdef __linux__
inline Display* display;
inline Window window;
inline Window root;
inline int screen;
inline GC gc;
inline XFontStruct* font;
inline Atom clipboardAtom;
inline Atom utf8Atom;
inline Atom textAtom;
inline int xfixes_event_base;
inline int xfixes_error_base;
#endif

class ClipboardManager
{

public:
    ClipboardManager()
    {
        logfile.open("mmry_debug.log");
        writeLog("________ NEW MMRY SESSION ________");
        writeLog("");
        writeLog("");
    }

    ~ClipboardManager()
    {
        writeLog("");
        writeLog("");
        writeLog("");
        writeLog("");
        logfile.close();
        std::cout << "ClipboardManager destructor called - cleaning up resources\n";
        stop();
    }

private:
    std::atomic<bool> hotkeyGrabbed{false};
    mutable std::ofstream logfile;
    ConfigManager config;

    // Helper method for logging
/*!
    Write Log

    !_method

    ----

    Appends a timestamped debug message to `mmry_debug.log` when
    `config.m_debugging` is enabled. Used throughout the manager for diagnostics
    without affecting normal runtime behavior.
*/
    void writeLog(const std::string& message) const
    {
        if (config.m_debugging)
        {
            auto now = std::chrono::system_clock::now();
            auto in_time_t = std::chrono::system_clock::to_time_t(now);
            logfile << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X") << " | " << message << std::endl;
        }
    }
//!

    void moveCursorWordLeft();
    void moveCursorWordRight();

public:

//// KEY HANDLING //////////////////////////////////////////////////////////////
///
///

#ifdef __linux__
        void handleKeyPress(XEvent* event);
#endif
        void handleKeyPressCommon(void* eventPtr);
        bool key_global_escape();

        // Edit Keys
        bool key_edit_escape();
        bool key_edit_save();
        bool key_edit_backspace();
        bool key_edit_delete();
        void key_edit_add_char(char c);
        bool key_edit_add_newline();
        bool key_edit_scroll_up();
        bool key_edit_scroll_down();

        // Help Keys
        bool key_help_hide();
        bool key_help_scroll_down();
        bool key_help_scroll_up();
        bool key_help_scroll_top();

        // Add Bookmark Group Dialog
        bool key_addmarks_name_start();
        bool key_addmarks_name_add_char(char c);
        bool key_addmarks_name_back();
        bool key_addmarks_name_hide();
        bool key_addmarks_create_group();
        bool key_addmarks_delete();
        bool key_addmarks_filter_activate();
        bool key_addmarks_enter_group();
        bool key_addmarks_parent_group();

        // View Bookmarks Dialog
        bool key_marks_show();
        bool key_marks_down();
        bool key_marks_up();
        bool key_marks_top();
        bool key_marks_bottom();
        bool key_marks_delete();
        bool key_marks_copy();
        bool key_marks_activate();
        bool key_marks_enter_group();
        bool key_marks_parent_group();

        // Pinned Clips
        bool key_pin_down();
        bool key_pin_up();
        bool key_pin_top();
        bool key_pin_bottom();
        bool key_pin_delete();
        bool key_pin_copy();

        // Add Clip to Bookmark Group
        bool key_addmarks_add();
        bool key_addmarks_down();
        bool key_addmarks_up();
        bool key_addmarks_top();
        bool key_addmarks_bottom();

        // Filter Mode
        bool key_filter_delete();
        bool key_filter_copy();
        bool key_filter_down();
        bool key_filter_up();

        // Command
        bool key_command_execute();
        bool key_command_down();
        bool key_command_up();
        bool key_command_detect();

        // Theme Command
        void previewSelectedTheme();
        bool key_theme_cancel();
        bool key_theme_apply();
        bool key_theme_down();
        bool key_theme_up();
        bool key_theme_top();
        bool key_theme_bottom();

        // Config Command
        bool key_config_cancel();
        bool key_config_select();
        bool key_config_down();
        bool key_config_up();
        bool key_config_top();
        bool key_config_bottom();

        // Main Clips List
        bool key_main_down();
        bool key_main_up();
        bool key_main_top();
        bool key_main_bottom();

        bool key_main_delete();
        bool key_main_filter_start();
        bool key_main_command_start();
        bool key_main_copy();
        bool key_main_addclip_start();
        bool key_main_help_start();
        bool key_main_accessmarks_start();
        bool key_main_pin_clip();
        bool key_main_pins_start();


        bool key_main_edit_start();
        bool key_edit_cursor_left();
        bool key_edit_cursor_right();
        bool key_edit_cursor_up();
        bool key_edit_cursor_down();
        bool key_edit_home();
        bool key_edit_end();

///
///
//// END KEY HANDLING //////////////////////////////////////////////////////////


    // Core Methods
    void updateWindowDimensions(int newWidth, int newHeight);
    void updateClipListWidth();
    void run();
    void setRunning(bool state);
    void stop();

    
#ifdef _WIN32
    HWND hwnd = nullptr;
    HFONT font = nullptr;

    char getCharFromMsg(MSG* msg);
#endif
    
    // Bookmark storage helpers
    void loadBookmarkGroups();
    void saveBookmarkGroups();
    void addClipToBookmarkGroup(const std::string& groupPath, const std::string& content);
    void deleteBookmarkGroup(const std::string& groupPath);
    std::string bookmarkFileForGroup(const std::string& groupPath) const;
    std::string parentGroupPath(const std::string& groupPath) const;
    std::string groupName(const std::string& groupPath) const;
    std::string joinGroupPath(const std::string& parentPath, const std::string& name) const;
    std::vector<std::string> getBookmarkClipLines(const std::string& groupPath) const;
    void setBookmarkClipLines(const std::string& groupPath, const std::vector<std::string>& lines) const;
    std::vector<BookmarkEntry> getBookmarkEntries(const std::string& parentPath, const std::string& filter = "") const;

    // Helper methods

    size_t getDisplayItemCount();
    size_t getActualItemIndex(size_t displayIndex);
    void updateFilteredItems();
                    
    void updateScrollOffset();
    void updateEditDialogScrollOffset();
    void updateConsoleScrollOffset();
    void updatePinnedScrollOffset();
    void updateAddBookmarkScrollOffset();
    void updateThemeSelectScrollOffset();
    void updateConfigSelectScrollOffset();
    void updateHelpDialogScrollOffset(int direction);

    
/*!
    Get Clip List Width

    !_method

    ----

    Returns the current computed width available for rendering clipboard list
    content, accounting for window margins and minimum width constraints.
*/
    int getClipListWidth() const
    {
        return clipListWidth;
    }
//!
    
/*!
    Get Window Width

    !_method

    ----

    Returns the current tracked window width used for layout, dialog sizing,
    and scroll calculations.
*/
    int getWindowWidth() const
    {
        return windowWidth;
    }
//!
    
/*!
    Get Window Height

    !_method

    ----

    Returns the current tracked window height used for layout, dialog sizing,
    and scroll calculations.
*/
    int getWindowHeight() const
    {
        return windowHeight;
    }
//!
    
    
    
    // Dialog positioning and sizing structure

    
/*!
    Execute Command

    !_method

    ----

    Parses and executes command-mode input. Supports `theme <name>` (direct
    switch), `theme` (enter live-preview theme picker), `config <key> <value>`
    (validate/update/save), and `config` (enter config picker). Unknown
    commands are currently logged to stdout as placeholders for future actions.
*/
    void executeCommand(const std::string& command)
    {
        // Parse command and arguments
        std::istringstream iss(command);
        std::string cmd;
        std::string args;
        
        if (iss >> cmd)
        {
            std::getline(iss, args);
            // Trim leading whitespace from args
            if (!args.empty() && args[0] == ' ')
            {
                args = args.substr(1);
            }
        }
        
        if (cmd == "theme")
        {
            if (!args.empty())
            {
                // Direct theme switch: "theme dracula"
                config.switchTheme(args);
            }
            else
            {
                // Enter theme selection mode: "theme"
                commandMode = false;
                cmd_themeSelectMode = true;
                availableThemes = config.discoverThemes();
                // Store original theme and apply first theme for preview
                if (!availableThemes.empty())
                {
                    config.originalTheme = config.theme;
                    selectedTheme = 0;
                    config.switchTheme(availableThemes[0]);
                }
                drawConsole();
            }
            return;
        }
        
        if (cmd == "config")
        {
            if (!args.empty())
            {
                std::cout << "DEBUG: Processing config command with args: '" << args << "'\n";
                // Parse "config key value" format
                std::istringstream configIss(args);
                std::string configKey, configValue;
                
                if (configIss >> configKey)
                {
                    std::string remaining;
                    std::getline(configIss, remaining);
                    // Trim leading whitespace from config value
                    if (!remaining.empty() && remaining[0] == ' ')
                    {
                        remaining = remaining.substr(1);
                    }
                    configValue = remaining;
                    
                    std::cout << "DEBUG: Parsed configKey='" << configKey << "', configValue='" << configValue << "'\n";
                    
                        // Validate and update config based on type
                    if (config.updateConfigValue(configKey, configValue))
                    {
                        std::cout << "DEBUG: updateConfigValue returned true, calling saveConfig()\n";
                        config.saveConfig();
                        std::cout << "Updated " << configKey << " = " << configValue << "\n";
                    }
                    else
                    {
                        std::cout << "DEBUG: updateConfigValue returned false\n";
                        std::cout << "Invalid value for " << configKey << ". Expected type: " << config.getConfigType(configKey) << "\n";
                    }
                }
                else
                {
                    std::cout << "DEBUG: Failed to parse config key from args\n";
                }
            }
            else
            {
                // Enter config selection mode: "config"
                commandMode = false;
                cmd_configSelectMode = true;
                availableConfigs = config.discoverConfigs();
                drawConsole();
            }
            return;
        }
        
        // Handle other commands (for future implementation)
        std::cout << "Command executed: " << command << "\n";
        
        // TODO: Add specific command implementations here
        // Examples:
        // - "delete" - delete selected item
        // - "pin" - pin selected item  
        // - "clear" - clear all items
        // - "export" - export clipboard history
    }
//!
    
/*!
    Add Clip To Pinned

    !_method

    ----

    Appends a clipboard item to the pinned clips file with a current timestamp
    and encrypted content (when enabled). Pinned entries are stored separately
    from the main clip history.
*/
    void addClipToPinned(const std::string& content)
    {
        std::ofstream file(config.pinnedFile, std::ios::app);
        
        if (file.is_open())
        {
            auto timestamp = std::chrono::system_clock::now().time_since_epoch().count();
            std::string contentToSave = encrypt(content, config);
            file << timestamp << "|" << contentToSave << "\n";
            file.close();
        }
    }
//!

/*!
    Create Window

    !_method

    ----

    Creates the platform window and graphics resources. On Linux it sets up the
    X11 window, minimum size hints, GC/font, WM hints, and dialog window type.
    Windows/macOS creation is handled in platform-specific paths elsewhere.
*/
    void createWindow()
    {
#ifdef __linux__
        // Create window with theme colors
        window = XCreateSimpleWindow(display, root, 
                                   config.windowX, config.windowY, 
                                   windowWidth, windowHeight,
                                   2, config.borderColor, config.backgroundColor);
        
        // Set window properties
        XStoreName(display, window, "MMRY");
        XSelectInput(display, window, ExposureMask | KeyPressMask | StructureNotifyMask);
        
        // Set minimum window size constraints
        XSizeHints hints;
        hints.flags = PMinSize;
        hints.min_width = MIN_WINDOW_WIDTH;
        hints.min_height = MIN_WINDOW_HEIGHT;
        XSetWMNormalHints(display, window, &hints);
        
        // Create graphics context
        gc = XCreateGC(display, window, 0, nullptr);
        XSetForeground(display, gc, config.textColor);
        
        // Load font (try to find a monospace font)
        font = XLoadQueryFont(display, "-*-fixed-medium-r-*-*-13-*-*-*-*-*-*-*");
        if (!font)
        {
            font = XLoadQueryFont(display, "fixed");
        }
        if (font)
        {
            XSetFont(display, gc, font->fid);
        }
        
        // Set window to be always on top and skip taskbar
        XWMHints wmHints;
        wmHints.flags = InputHint | StateHint;
        wmHints.input = True;
        wmHints.initial_state = NormalState;
        XSetWMHints(display, window, &wmHints);
        
        // Set window type to dialog
        Atom atom_type = XInternAtom(display, "_NET_WM_WINDOW_TYPE", False);
        Atom atom_dialog = XInternAtom(display, "_NET_WM_WINDOW_TYPE_DIALOG", False);
        XChangeProperty(display, window, atom_type, XA_ATOM, 32, PropModeReplace, 
                       (unsigned char*)&atom_dialog, 1);
#endif

#ifdef _WIN32
        // Windows window creation
#endif

#ifdef __APPLE__
        // macOS window creation
#endif
    }
//!
    
/*!
    Setup Hotkeys

    !_method

    ----

    Registers the Linux global Ctrl+Alt+C hotkey with retries and lock-mask
    variants (NumLock/CapsLock). Installs a temporary X11 error handler to
    detect BadAccess grab failures and logs a warning if grabbing fails.
*/
    void setupHotkeys()
    {
#ifdef __linux__
        // First, ensure X11 is fully synchronized
        XSync(display, False);
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
        // Install X11 error handler to catch grab failures
        auto oldHandler = XSetErrorHandler([](Display* /*d*/, XErrorEvent* e) -> int {
            if (e->error_code == BadAccess)
            {
                std::cerr << "X11 Error: BadAccess when trying to grab key\n";
                return 0;
            }
            return 0;
        });
        
        // Try multiple times with exponential backoff
        const int MAX_RETRIES = 5;
        bool success = false;
        
        for (int retry = 0; retry < MAX_RETRIES && !success; retry++)
        {
            if (retry > 0)
            {
                std::cerr << "Retry " << retry << " of " << MAX_RETRIES << "...\n";
                std::this_thread::sleep_for(std::chrono::milliseconds(500 * retry));
            }
            
            // First ungrab any existing grabs
            XUngrabKey(display, AnyKey, AnyModifier, root);
            XSync(display, False);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            
            // Try to grab the key
            KeyCode keycode = XKeysymToKeycode(display, XK_c);
            
            // Grab with all possible combinations of NumLock and CapsLock
            // since these can interfere with modifier detection
            unsigned int modifiers[] =
            {
                ControlMask | Mod1Mask,                    // Ctrl+Alt
                ControlMask | Mod1Mask | Mod2Mask,         // Ctrl+Alt+NumLock
                ControlMask | Mod1Mask | LockMask,         // Ctrl+Alt+CapsLock
                ControlMask | Mod1Mask | Mod2Mask | LockMask // Ctrl+Alt+NumLock+CapsLock
            };
            
            bool grabFailed = false;
            for (unsigned int mod : modifiers)
            {
                int result = XGrabKey(display, keycode, mod, root, True, 
                                     GrabModeAsync, GrabModeAsync);
                
                // Force synchronization to detect errors immediately
                XSync(display, False);
                
                if (result == BadAccess)
                {
                    grabFailed = true;
                    break;
                }
            }
            
            if (!grabFailed)
            {
                success = true;
                hotkeyGrabbed = true;
                std::cout << "Successfully grabbed Ctrl+Alt+C hotkey\n";
            }
        }
        
        // Restore old error handler
        XSetErrorHandler(oldHandler);
        
        if (!success)
        {
            std::cerr << "CRITICAL: Failed to grab Ctrl+Alt+C hotkey after " 
                      << MAX_RETRIES << " attempts!" << std::endl;
            std::cerr << "Another application may be using this hotkey." << std::endl;
            std::cerr << "MMRY will still work, but you'll need to focus the window manually." << std::endl;
        }
        
        // Select KeyPress events on root window
        XSelectInput(display, root, KeyPressMask | KeyReleaseMask);
        XSync(display, False);
#endif
    }
//!

    
/*!
    Show Window

    !_method

    ----

    Makes the application window visible on the active platform and marks the
    internal `visible` state. Used by hotkey activation and startup flows.
*/
    void showWindow()
    {
        std::cout << "Visible: " << visible << "\n";

        if (!visible)
        {
#ifdef __linux__
            XMapWindow(display, window);
#endif
#ifdef _WIN32
            ShowWindow(hwnd, SW_SHOW);
#endif
            visible = true;
            std::cout << "Window shown\n";
        }
    }
//!
    
/*!
    Hide Window

    !_method

    ----

    Hides the application window, persisting window position/config before
    unmapping on Linux or hiding on Windows. Updates internal `visible` state.
*/
    void hideWindow()
    {
        if (visible)
        {
#ifdef __linux__
            updateWindowPosition();
            config.saveConfig();
            XUnmapWindow(display, window);
#endif
#ifdef _WIN32
            if (hwnd)
            {
                std::cout << "Calling ShowWindow(SW_HIDE)\n";
                updateWindowPosition();
                config.saveConfig();
                ShowWindow(hwnd, SW_HIDE);
            }
            else
            {
                std::cout << "hwnd is null!\n";
            }
#endif
            visible = false;
            std::cout << "Window hidden\n";
        }
    }
//!

/*!
    Update Window Position

    !_method

    ----

    Reads the current top-left window coordinates from the platform windowing
    system and stores them in config so the window reopens at the same position.
*/
    void updateWindowPosition()
    {
#ifdef __linux__
        if (!display)
        {
            return;
        }
        Window child;
        int x { 0 };
        int y { 0 };
        if (XTranslateCoordinates(display, window, root, 0, 0, &x, &y, &child))
        {
            config.windowX = x;
            config.windowY = y;
        }
#endif
#ifdef _WIN32
        if (hwnd)
        {
            RECT rect;
            if (GetWindowRect(hwnd, &rect))
            {
                config.windowX = rect.left;
                config.windowY = rect.top;
            }
        }
#endif
    }
//!

/*!
    Restore Window Geometry

    !_method

    ----

    Applies saved window position/size from config, clamping to minimum
    dimensions. Uses X11 resize/move or Win32 SetWindowPos, then updates cached
    dimensions and layout-dependent values.
*/
    void restoreWindowGeometry()
    {
        if (config.windowWidth < MIN_WINDOW_WIDTH)
        {
            config.windowWidth = MIN_WINDOW_WIDTH;
        }
        if (config.windowHeight < MIN_WINDOW_HEIGHT)
        {
            config.windowHeight = MIN_WINDOW_HEIGHT;
        }
#ifdef __linux__
        if (!display)
        {
            return;
        }
        XResizeWindow(display, window, config.windowWidth, config.windowHeight);
        XMoveWindow(display, window, config.windowX, config.windowY);
        XSync(display, False);
#endif
#ifdef _WIN32
        if (hwnd)
        {
            RECT rect { 0, 0, config.windowWidth, config.windowHeight };
            AdjustWindowRectEx(&rect, WS_OVERLAPPEDWINDOW, FALSE, WS_EX_CLIENTEDGE);
            SetWindowPos(hwnd, NULL, config.windowX, config.windowY,
                         rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);
        }
#endif
        updateWindowDimensions(config.windowWidth, config.windowHeight);
    }
//!

    void drawConsole();

    
#ifdef __linux__
    void requestClipboardContent();
    void handleSelectionNotify(XEvent* event);
#endif

    void processClipboardContent(const std::string& content);
    void copyToClipboard(const std::string& content);
    
    void saveToFile();
    void loadFromFile();

};

#endif // CLIPBOARD_MANAGER_H
