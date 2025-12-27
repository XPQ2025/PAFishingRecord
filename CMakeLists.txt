cmake_minimum_required(VERSION 3.31)
project(PAFishingRecord)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS ${PROJECT_SOURCE_DIR}/ui)

set(Qt6_DIR "D:/Qt/6.9.3/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Sql
        REQUIRED)

add_executable(PAFishingRecord
        main.cpp
        src/mainwindow.cpp
        include/mainwindow.h
        include/utils/DialogUtils.h
        ui/mainwindow.ui
        resource/logo.rc
        resource/resources.qrc
        src/utils/DialogUtils.cpp
        src/utils/SQLiteUtils.cpp
        include/utils/SQLiteUtils.h
        src/utils/CvImageUtils.cpp
        include/utils/CvImageUtils.h
        src/utils/ScreenUtils.cpp
        include/utils/ScreenUtils.h
        src/utils/WindowUtils.cpp
        include/utils/WindowUtils.h
        src/utils/TesseractUtils.cpp
        include/utils/TesseractUtils.h
        src/utils/TesseractUtils.cpp
        src/utils/ImageUtils.cpp
        include/utils/ImageUtils.h
        src/utils/ConfigUtils.cpp
        include/utils/ConfigUtils.h
        src/helpwindow.cpp
        include/helpwindow.h
        ui/helpwindow.ui
)

set_target_properties(PAFishingRecord PROPERTIES WIN32_EXECUTABLE TRUE)

find_package(OpenCV REQUIRED)
find_package(Tesseract REQUIRED)
find_package(Qt6 COMPONENTS Core Gui Widgets Sql Multimedia REQUIRED)

target_include_directories(PAFishingRecord PUBLIC ${PROJECT_SOURCE_DIR})

target_link_libraries(PAFishingRecord
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::Sql
        Tesseract::libtesseract
        Qt6::Multimedia
        ${OpenCV_LIBS}
)

if (WIN32)
    set(DEBUG_SUFFIX)
    set(VCPKG_DEBUG_BIN_DIR "")
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
        set(VCPKG_DEBUG_BIN_DIR "/debug")
    endif ()

    get_filename_component(QT_INSTALL_PATH "${Qt6_DIR}" DIRECTORY)
    get_filename_component(QT_INSTALL_PATH "${QT_INSTALL_PATH}" DIRECTORY)
    get_filename_component(QT_INSTALL_PATH "${QT_INSTALL_PATH}" DIRECTORY)

    foreach (QT_LIB Core Gui Widgets Sql)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QT_INSTALL_PATH}/bin/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
    endforeach()

    set(QT_PLUGINS_DIR "${QT_INSTALL_PATH}/plugins")
    set(TARGET_PLUGINS_DIR "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins")

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${TARGET_PLUGINS_DIR}/platforms")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${TARGET_PLUGINS_DIR}/sqldrivers")

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${QT_PLUGINS_DIR}/platforms/qwindows${DEBUG_SUFFIX}.dll"
            "${TARGET_PLUGINS_DIR}/platforms/")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${QT_PLUGINS_DIR}/sqldrivers/qsqlite${DEBUG_SUFFIX}.dll"
            "${TARGET_PLUGINS_DIR}/sqldrivers/")

    if (DEFINED VCPKG_INSTALLED_DIR)
        file(GLOB OPENCV_DLLS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}${VCPKG_DEBUG_BIN_DIR}/bin/opencv_*.dll")
        if(OPENCV_DLLS)
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${OPENCV_DLLS}
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endif()

        file(GLOB TESSERACT_DLLS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}${VCPKG_DEBUG_BIN_DIR}/bin/tesseract*.dll")
        if(TESSERACT_DLLS)
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${TESSERACT_DLLS}
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endif()

        file(GLOB LEPTONICA_DLLS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}${VCPKG_DEBUG_BIN_DIR}/bin/lept*.dll")
        if(LEPTONICA_DLLS)
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${LEPTONICA_DLLS}
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>")
        endif()
    endif()

endif()