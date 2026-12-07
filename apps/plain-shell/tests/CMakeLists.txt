# SPDX-License-Identifier: GPL-3.0-or-later
find_package(Qt6 6.8 REQUIRED COMPONENTS Test)

function(plain_shell_test name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE plainshell_core Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")
endfunction()

plain_shell_test(tst_desktopentry cpp/tst_desktopentry.cpp)
plain_shell_test(tst_appcatalog cpp/tst_appcatalog.cpp)
plain_shell_test(tst_notifications cpp/tst_notifications.cpp)
plain_shell_test(tst_screenlock cpp/tst_screenlock.cpp)
plain_shell_test(tst_settings cpp/tst_settings.cpp)

# Notifications sur un vrai bus de session (dbus-run-session), sans démon de bureau.
add_executable(tst_notifications_dbus cpp/tst_notifications_dbus.cpp)
target_link_libraries(tst_notifications_dbus PRIVATE plainshell_core Qt6::Test)
add_test(NAME tst_notifications_dbus
         COMMAND dbus-run-session -- $<TARGET_FILE:tst_notifications_dbus>)
set_tests_properties(tst_notifications_dbus PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")


