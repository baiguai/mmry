#include "main.h"
#include "key_translation/key_translation.h"
#include "config/keys_config.h"
#include "help/help.h"
#include "ui/ui.h"
#include "config/config.h"
#include "utils/utils.h"
#include "clipboard/clipboard_manager.h"



/*[/Introduction]
    Mmry is a keyboard-driven clipboard manager...
    For those who love Vim.
*/

//!_coderoot=/Source Code

//!_structure=/Project Structure


/*!
    Move Cursor Word Left

    !_method

    ----

    Moves the edit dialog cursor to the start of the previous word on the
    current logical line. Skips trailing whitespace left of the cursor, then
    skips non-whitespace characters to land on the word boundary.
*/
void ClipboardManager::moveCursorWordLeft()
{
    std::string currentLine = "";
    std::istringstream iss(editDialogInput);
    for (size_t i = 0; i <= editDialogCursorLine; ++i)
    {
        std::getline(iss, currentLine);
    }

    if (editDialogCursorPos > 0)
    {
        size_t pos = editDialogCursorPos;
        while (pos > 0 && isspace(currentLine[pos - 1]))
        {
            pos--;
        }
        while (pos > 0 && !isspace(currentLine[pos - 1]))
        {
            pos--;
        }
        editDialogCursorPos = pos;
    }
}
//!

/*!
    Move Cursor Word Right

    !_method

    ----

    Moves the edit dialog cursor to the start of the next word on the current
    logical line. Advances past the current non-whitespace run, then past any
    following whitespace to reach the next word.
*/
void ClipboardManager::moveCursorWordRight()
{
    std::string currentLine = "";
    std::istringstream iss(editDialogInput);
    for (size_t i = 0; i <= editDialogCursorLine; ++i)
    {
        std::getline(iss, currentLine);
    }

    if (editDialogCursorPos < currentLine.length())
    {
        size_t pos = editDialogCursorPos;
        while (pos < currentLine.length() && !isspace(currentLine[pos]))
        {
            pos++;
        }
        while (pos < currentLine.length() && isspace(currentLine[pos]))
        {
            pos++;
        }
        editDialogCursorPos = pos;
    }
}
//!

/*!
    String to Lower

    !_method

    ----

    Returns a lowercase copy of `str` using `std::tolower` on unsigned chars.
    Used for case-insensitive matching in filters and bookmark lookups.
*/
std::string stringToLower(const std::string& str)
{
    std::string lower_str;

    lower_str.reserve(str.length());

    std::transform(str.begin(), str.end(), std::back_inserter(lower_str),
                   [](unsigned char c){ return std::tolower(c); });

    return lower_str;
}
//!

/*!
    Global Pointer for Signal Handling

    ----
*/
//>>
ClipboardManager* g_manager = nullptr;

#include <signal.h>

void signal_handler(int signal)
{
    std::cout << "\nReceived signal " << signal << ", cleaning up...\n";

    if (g_manager)
    {
        // Just set running to false, don't join in signal handler
        g_manager->setRunning(false);
    }
    exit(0);
}
//<<
//!



/*!
    Windows - Window Proc Handler

    ----
*/
//>>
#ifdef _WIN32
LRESULT CALLBACK MMRYWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    // Get the ClipboardManager instance
    ClipboardManager* manager = nullptr;

    if (msg == WM_NCCREATE)
    {
        // Store instance pointer
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        manager = (ClipboardManager*)pCreate->lpCreateParams;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)manager);
    }
    else
    {
        manager = (ClipboardManager*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    }
    
    switch (msg)
    {
        case WM_SIZE:
            if (manager)
            {
                int newWidth = LOWORD(lParam);
                int newHeight = HIWORD(lParam);
                manager->updateWindowDimensions(newWidth, newHeight);
                manager->drawConsole();
            }
            return 0;

        case WM_KEYDOWN:
            // Process WM_KEYDOWN only - this prevents double processing
            if (manager)
            {
                MSG winMsg = {hwnd, msg, wParam, lParam, 0, 0, 0};
                manager->handleKeyPressCommon(&winMsg);
            }
            return 0;

        case WM_CHAR:
            // Skip WM_CHAR to prevent double processing
            // All key handling is done via WM_KEYDOWN
            return 0;

        case WM_PAINT:
            if (manager)
            {
                PAINTSTRUCT ps;
                BeginPaint(hwnd, &ps);
                manager->drawConsole();
                EndPaint(hwnd, &ps);
            }
            return 0;

        case WM_ERASEBKGND:
            // Return 1 to indicate we handled background erasing
            // This prevents Windows from erasing to white
            return 1;

        case WM_CLIPBOARDUPDATE:
            if (manager)
            {
                if (OpenClipboard(hwnd))
                {
                    if (IsClipboardFormatAvailable(CF_TEXT))
                    {
                        HANDLE hData = GetClipboardData(CF_TEXT);
                        if (hData)
                        {
                            char* pszText = static_cast<char*>(GlobalLock(hData));
                            if (pszText)
                            {
                                manager->processClipboardContent(pszText);
                                GlobalUnlock(hData);
                            }
                        }
                    }
                    CloseClipboard();
                }
            }
            return 0;

        case WM_DESTROY:
            if (manager)
            {
                RemoveClipboardFormatListener(hwnd);
            }
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}
#endif
//<<
//!




/*!
    Linux Main

    !_method
*/
int main_linux()
{
#ifdef __linux__
        // Install signal handlers for graceful shutdown
        signal(SIGTERM, signal_handler);
        signal(SIGINT, signal_handler);

        SingleInstance guard("Mmry");
        if (guard.isAnotherInstanceRunning())
        {
            std::cerr << "Another instance is already running. Exiting.\n";
            return 1;
        }
        
        // Install temporary error handler
        XErrorHandler oldHandler = XSetErrorHandler(ignore_x11_errors);
        (void)oldHandler; // Suppress unused variable warning

        ClipboardManager manager;
        g_manager = &manager;
        manager.run();
        g_manager = nullptr;
#endif

    return 0;
}
//!

/*!
    Windows Main

    !_method
*/
int main_windows()
{
#ifdef _WIN32
        // Check for another instance using a named mutex
        HANDLE hMutex = CreateMutexA(NULL, TRUE, "Global\\MmryClipboardManager");
        if (GetLastError() == ERROR_ALREADY_EXISTS)
        {
            std::cerr << "Another instance is already running. Exiting.\n";
            if (hMutex)
            {
                CloseHandle(hMutex);
            }
            MessageBoxA(NULL, "MMRY is already running.", "MMRY", MB_OK | MB_ICONINFORMATION);
            return 1;
        }

        // Install signal handlers for graceful shutdown
        signal(SIGTERM, signal_handler);
        signal(SIGINT, signal_handler);

        ClipboardManager manager;
        g_manager = &manager;
        manager.run();
        g_manager = nullptr;

        // Clean up mutex
        if (hMutex)
        {
            ReleaseMutex(hMutex);
            CloseHandle(hMutex);
        }
#endif

    return 0;
}
//!


/*!
    Main

    !_method
*/
int main()
{
    keys::loadNextToExecutable();

    if (main_linux())
    {
        return 1;
    }

    if (main_windows())
    {
        return 1;
    }

    return 0;
}
//!



/*[/About]
    Mmry was created by Baiguai.
*/
