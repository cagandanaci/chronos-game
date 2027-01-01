cmake_minimum_required(VERSION 3.28)
project(ChronosGame LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(SFML_DIR "C:/SFML/lib/cmake/SFML" CACHE PATH "Path to installed SFML" FORCE)

find_package(SFML 3 COMPONENTS Graphics System Audio Main)

if(NOT SFML_FOUND)
    message(STATUS "SFML not found locally, fetching 3.1.0")
    include(FetchContent)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

# Add all the files you added in SOURCES.
set(SOURCES
    src/main.cpp
    src/Random.cpp

    src/Application/Application.cpp
    src/Application/GameSave.cpp
    src/Application/Input.cpp
    src/Application/MusicPlayer.cpp
    src/Application/SoundPlayer.cpp
    
    src/GameEntitiesAndComponents/AnimationComponent.cpp
    src/GameEntitiesAndComponents/Entity.cpp
    src/GameEntitiesAndComponents/Pawn.cpp
    src/GameEntitiesAndComponents/Projectile.cpp
    src/GameEntitiesAndComponents/ProjectileComponent.cpp
    src/GameEntitiesAndComponents/Upgrade.cpp

    src/GameEntitiesAndComponents/Enemies/Enemy.cpp
    src/GameEntitiesAndComponents/Enemies/Boss.cpp
    src/GameEntitiesAndComponents/Enemies/Knight.cpp
    src/GameEntitiesAndComponents/Enemies/Wizard.cpp
    src/GameEntitiesAndComponents/Enemies/Minotaur.cpp
    src/GameEntitiesAndComponents/Enemies/Robot.cpp
    src/GameEntitiesAndComponents/Enemies/BossRobot.cpp

    src/GUI/GUI_Bar.cpp
    src/GUI/GUI_BoundLabel.cpp
    src/GUI/GUI_Button.cpp
    src/GUI/GUI_Component.cpp
    src/GUI/GUI_Container.cpp
    src/GUI/GUI_Image.cpp
    src/GUI/GUI_Label.cpp
    src/GUI/GUI_PermUpgradeList.cpp
    src/GUI/GUI_PopUp.cpp
    src/GUI/GUI_TempUpgradeList.cpp

    src/SceneGraph/SceneNode.cpp
    src/SceneGraph/SpriteNode.cpp
    
    src/StateSystem/BaseState.cpp
    src/StateSystem/GameState.cpp
    src/StateSystem/MenuBackgroundState.cpp
    src/StateSystem/MenuState.cpp
    src/StateSystem/OverlayState.cpp
    src/StateSystem/PauseState.cpp
    src/StateSystem/StateStack.cpp
    src/StateSystem/TitleState.cpp
    src/StateSystem/YouDiedState.cpp

    src/World/Room.cpp
    src/World/World.cpp
)
add_executable(main ${SOURCES} "src/GameEntitiesAndComponents/Player.cpp")

# This sets the name of the .exe file and hides the console.
set_target_properties(main PROPERTIES 
    OUTPUT_NAME "prototype"
    WIN32_EXECUTABLE $<CONFIG:Release>
)

# This lets plain includes such as "SceneNode.h" work from any folder.
target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Application
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameEntitiesAndComponents
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameEntitiesAndComponents/Enemies
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GUI
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ResourceManagement
    ${CMAKE_CURRENT_SOURCE_DIR}/src/SceneGraph
    ${CMAKE_CURRENT_SOURCE_DIR}/src/StateSystem
    ${CMAKE_CURRENT_SOURCE_DIR}/src/World
)

# Copy the assets folder next to the executable on every build.
if(EXISTS ${CMAKE_SOURCE_DIR}/assets)
    add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:main>/assets
    )   
    add_dependencies(main copy_assets)
endif()
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE SFML::Graphics SFML::System SFML::Audio)

if(WIN32)
    target_link_libraries(main PRIVATE SFML::Main)
endif()

# Precompiled header.
target_precompile_headers(main PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h"
)

# Copy SFML's DLLs next to the executable after the build.
add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy -t
            $<TARGET_FILE_DIR:main> $<TARGET_RUNTIME_DLLS:main>
    COMMAND_EXPAND_LISTS)
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
