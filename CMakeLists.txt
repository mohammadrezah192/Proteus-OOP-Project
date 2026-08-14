cmake_minimum_required(VERSION 3.19)
project(simulation_menu LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()
set(CMAKE_AUTORCC ON)
qt_add_executable(simulation_menu
    WIN32 MACOSX_BUNDLE
    main.cpp
    simulationmenu.cpp
    simulationmenu.h
    simulationmenu.ui
    resources.qrc
    componentsearchdialog.h componentsearchdialog.cpp
)

target_link_libraries(simulation_menu
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS simulation_menu
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET simulation_menu
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
