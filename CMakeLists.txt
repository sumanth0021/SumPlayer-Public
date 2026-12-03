cmake_minimum_required(VERSION 3.20)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" SAMEKNPLAYER_VERSION LIMIT_COUNT 1)
project(SameknPlayer VERSION ${SAMEKNPLAYER_VERSION} LANGUAGES CXX)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS VERSION)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/qt")
find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia Network)
set(CMAKE_AUTOMOC ON)


set(FFMPEG_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/ffmpeg" CACHE PATH "FFmpeg shared development package")
set(FFMPEG_INCLUDE_DIR "${FFMPEG_DIR}/include")
set(FFMPEG_LIB_DIR "${FFMPEG_DIR}/lib")

set(VCPKG_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/vcpkg/installed/x64-windows" CACHE PATH "vcpkg installation prefix containing libass")
set(LIBASS_INCLUDE_DIR "${VCPKG_DIR}/include")
set(LIBASS_LIB_DIR "${VCPKG_DIR}/lib")
set(LIBASS_BIN_DIR "${VCPKG_DIR}/bin")

add_executable(SameknPlayer WIN32
    src/main.cpp
    src/core/app/AppSettings.cpp
    src/core/audio/AudioDecoder.cpp
    src/core/audio/AudioOutput.cpp
    src/core/media/MediaFile.cpp
    src/core/media/MediaProbe.cpp
    src/core/media/ThumbnailGenerator.cpp
    src/core/playback/PlaybackEngine.cpp
    src/core/playback/PlayerState.cpp
    src/core/playlist/Playlist.cpp
    src/core/playlist/PlaylistManager.cpp
    src/core/playlist/PlaylistStore.cpp
    src/ui/dialogs/CreatePlaylistDialog.cpp
    src/ui/screens/HomeScreen.cpp
    src/ui/screens/PlaylistDetailScreen.cpp
    src/ui/screens/SettingsScreen.cpp
    src/ui/dialogs/UpdateChecker.cpp
    src/ui/widgets/ActionCard.cpp
    src/ui/widgets/ClickableSlider.cpp
    src/ui/widgets/PlaylistCardWidget.cpp
    src/ui/widgets/PlaylistItemWidget.cpp
    src/ui/widgets/VideoWidget.cpp
    src/ui/windows/MainWindow.cpp
    src/core/app/ThemeManager.cpp
    src/core/app/UIWidgetFactory.cpp
    assets/app.rc
    )

file(GLOB FFMPEG_RUNTIME_DLLS CONFIGURE_DEPENDS "${FFMPEG_DIR}/bin/*.dll")
set(FFMPEG_RUNTIME_COPY_COMMANDS)
foreach(FFMPEG_RUNTIME_DLL IN LISTS FFMPEG_RUNTIME_DLLS)
    list(APPEND FFMPEG_RUNTIME_COPY_COMMANDS
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${FFMPEG_RUNTIME_DLL}"
            "$<TARGET_FILE_DIR:SameknPlayer>"
    )
endforeach()

file(GLOB FFMPEG_RUNTIME_DLLS CONFIGURE_DEPENDS "${FFMPEG_DIR}/bin/*.dll")
set(FFMPEG_RUNTIME_COPY_COMMANDS)
foreach(FFMPEG_RUNTIME_DLL IN LISTS FFMPEG_RUNTIME_DLLS)
    list(APPEND FFMPEG_RUNTIME_COPY_COMMANDS
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${FFMPEG_RUNTIME_DLL}"
            "$<TARGET_FILE_DIR:SameknPlayer>"
    )
endforeach()

add_custom_command(TARGET SameknPlayer POST_BUILD
    ${FFMPEG_RUNTIME_COPY_COMMANDS}
    ${FFMPEG_RUNTIME_COPY_COMMANDS}
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${LIBASS_BIN_DIR}
        $<TARGET_FILE_DIR:SameknPlayer>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:SameknPlayer>/assets
)

target_include_directories(SameknPlayer PRIVATE
    src
    ${FFMPEG_INCLUDE_DIR}
    ${LIBASS_INCLUDE_DIR}
    )

target_compile_definitions(SameknPlayer PRIVATE SAMEKNPLAYER_VERSION="${PROJECT_VERSION}"
    SAMEKN_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    SAMEKN_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    SAMEKN_VERSION_PATCH=${PROJECT_VERSION_PATCH})
target_link_libraries(SameknPlayer PRIVATE
    Qt6::Network
    wintrust
    shell32
    Qt6::Widgets
    Qt6::Multimedia
    dwmapi
    dwmapi
    ${FFMPEG_LIB_DIR}/avcodec.lib
    ${FFMPEG_LIB_DIR}/avformat.lib
    ${FFMPEG_LIB_DIR}/avutil.lib
    ${FFMPEG_LIB_DIR}/swscale.lib
    ${FFMPEG_LIB_DIR}/swresample.lib
    ${LIBASS_LIB_DIR}/ass.lib
)

qt_import_plugins(SameknPlayer)

