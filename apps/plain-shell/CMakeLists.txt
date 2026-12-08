# SPDX-License-Identifier: GPL-3.0-or-later
# Plain Shell : shell Qt 6.8 / QML natif pour PlainOS (Debian 13).
cmake_minimum_required(VERSION 3.25)
project(PlainShell VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick DBus)
qt_standard_project_setup(REQUIRES 6.8)

# Logique métier testable sans interface graphique.
add_library(plainshell_core STATIC
    src/TextUtils.cpp
    src/DesktopEntry.cpp
    src/AppCatalog.cpp
    src/AppFilterModel.cpp
    src/IconProvider.cpp
    src/Notifications.cpp
    src/NotificationService.cpp
    src/ScreenLock.cpp
    src/ShellSettings.cpp
)
target_include_directories(plainshell_core PUBLIC src)
target_link_libraries(plainshell_core PUBLIC Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::DBus)
target_compile_options(plainshell_core PRIVATE -Wall -Wextra)

file(GLOB PLAIN_SHELL_QML RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} CONFIGURE_DEPENDS qml/*.qml)
set_source_files_properties(qml/Tokens.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_executable(plain-shell src/main.cpp)
target_link_libraries(plain-shell PRIVATE plainshell_core)
qt_add_qml_module(plain-shell
    URI PlainShell
    VERSION 1.0
    OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/PlainShell
    QML_FILES ${PLAIN_SHELL_QML}
)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
