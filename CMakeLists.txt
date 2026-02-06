cmake_minimum_required(VERSION 3.16)

project(Frontend_rulliera VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appFrontend_rulliera
    main.cpp
)

qt_add_qml_module(appFrontend_rulliera
    URI Frontend_rulliera
    QML_FILES
        Main.qml
        SOURCES modbusclient.h modbusclient.cpp
        SOURCES dbset.h dbset.cpp
        SOURCES rulliera.h rulliera.cpp
        RESOURCES resources.qrc
        QML_FILES secondpage.qml
        QML_FILES
        QML_FILES MainPage.qml
        SOURCES
        SOURCES rullieracontroller.h rullieracontroller.cpp
        SOURCES rullieramodel.h rullieramodel.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appFrontend_rulliera PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appFrontend_rulliera
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appFrontend_rulliera
    PRIVATE Qt6::Quick Qt6::Sql
)

include(GNUInstallDirs)
install(TARGETS appFrontend_rulliera
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
