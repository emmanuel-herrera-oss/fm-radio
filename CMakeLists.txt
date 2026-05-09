cmake_minimum_required(VERSION 3.16)

project(fmsdr VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appfmsdr
    radio_worker.cpp
    main.cpp
)
add_subdirectory(radio)
target_compile_features(appfmsdr PRIVATE cxx_std_20)
target_link_libraries(appfmsdr PRIVATE radio)

qt_add_qml_module(appfmsdr
    URI fmsdr
    QML_FILES
        Main.qml
        QML_FILES CarRadio.qml
        SOURCES radio_worker.h radio_worker.cpp
        SOURCES SimpleIni.h
        QML_FILES ButtonBackground.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appfmsdr PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appfmsdr
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appfmsdr
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appfmsdr
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
