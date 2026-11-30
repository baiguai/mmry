#!/bin/bash

# Central configuration - edit values here, all scripts pick them up

APP_NAME="mmry"

SOURCES=(
    "src/config/config.cpp"
    "src/help/help.cpp"
    "src/key_translation/key_translation.cpp"
    "src/config/keys_config.cpp"
    "src/main.cpp"
    "src/ui/ui_linux.cpp"
    "src/ui/ui_win32.cpp"
    "src/utils/utils.cpp"
    "src/key_handling/key_press_common.cpp"
    "src/key_handling/key_escape.cpp"
    "src/key_handling/key_edit.cpp"
    "src/key_handling/key_help.cpp"
    "src/key_handling/key_pinned.cpp"
    "src/key_handling/key_filter.cpp"
    "src/bookmarks/storage.cpp"
    "src/bookmarks/add_dialog.cpp"
    "src/bookmarks/add_dialog_navigation.cpp"
    "src/bookmarks/view_dialog.cpp"
    "src/bookmarks/scrolling.cpp"
    "src/ui/ui_framework.cpp"
    "src/command/command_general.cpp"
    "src/command/theme.cpp"
    "src/command/config.cpp"
    "src/main_list/navigation.cpp"
    "src/main_list/manage.cpp"
    "src/main_list/edit.cpp"
    "src/helpers/ui/general.cpp"
    "src/core/run.cpp"
    "src/core/window.cpp"
    "src/scrolling/scrolling.cpp"
    "src/ui/ui.cpp"
    "src/clipboard/clipboard.cpp"
    "src/io/io.cpp"
)

HEADERS=(
    "src/config/config.h"
    "src/help/help.h"
    "src/key_translation/key_translation.h"
    "src/config/keys_config.h"
    "src/main.h"
    "src/ui/ui.h"
    "src/ui/ui_framework.h"
    "src/utils/utils.h"
)
