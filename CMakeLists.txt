cmake_minimum_required(VERSION 3.16)

project(tet VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(apptet
    src/main.cpp
)

include_directories(${CMAKE_SOURCE_DIR}/header)

qt_add_qml_module(apptet
    URI tet
    QML_FILES
        qml/Main.qml
        qml/canvas/MapCanvas.qml
        qml/canvas/BlockCanvas.qml
        qml/canvas/NextBlockCanvas.qml
        qml/canvas/effect/ClearLineEffectCanvas.qml
        qml/canvas/effect/DirectFallEffectCanvas.qml
    SOURCES
        header/gamecontroller.h
        header/block.h
        header/element.h
        header/map.h
        src/gamecontroller.cpp
        src/element.cpp
        src/map.cpp
        src/block.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(apptet PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apptet
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS apptet
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
