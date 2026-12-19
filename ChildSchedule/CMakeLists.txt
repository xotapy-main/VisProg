cmake_minimum_required(VERSION 3.21)
project(ChildSchedule LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    QuickControls2
    Widgets
)

qt_add_executable(ChildSchedule
    main.cpp
    child.h child.cpp
    teacher.h teacher.cpp
    lesson.h lesson.cpp
    schedulecomponent.h schedulecomponent.cpp
    command.h command.cpp
    schedulemodel.h schedulemodel.cpp
    exportmanager.h exportmanager.cpp
    remindermanager.h remindermanager.cpp
)

qt_add_resources(ChildSchedule "qml_resources"
    PREFIX "/"
    FILES
        qml/Main.qml
        qml/Light/Button.qml
        qml/Light/DialogButtonBox.qml
        qml/Light/Dialog.qml
        qml/Light/qmldir
)

target_link_libraries(ChildSchedule PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Widgets
)

if(APPLE)
    set_target_properties(ChildSchedule PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.example.ChildSchedule"
        MACOSX_BUNDLE_BUNDLE_NAME "Child Schedule"
    )
endif()
