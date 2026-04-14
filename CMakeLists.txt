cmake_minimum_required(VERSION 3.19)
project(bode_diagramm LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts PrintSupport)

qt_standard_project_setup()

qt_add_executable(bode_diagramm
    WIN32 MACOSX_BUNDLE
    main.cpp
    bode_diagramm.cpp
    bode_diagramm.h
    bode_diagramm.ui
)

target_link_libraries(bode_diagramm
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Charts
        Qt::PrintSupport
)

install(TARGETS bode_diagramm
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET bode_diagramm
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
