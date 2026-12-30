cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)

project (GameDevelopmentProject)

set(PROJECT_SOURCE_FILES
  source/main.cpp
  source/Game.h
  source/Game.cpp
  source/Player.h
  source/Player.cpp
  source/Gun.h
  source/Gun.cpp
  source/ImpactMarker.h
  source/ImpactMarker.cpp
  source/Grenade.h
  source/Grenade.cpp
  source/JumpPlatform.h
  source/JumpPlatform.cpp
  source/BulletTracer.h
  source/BulletTracer.cpp
  source/ScopeOverlay.h
  source/ScopeOverlay.cpp
)

include_directories(engine/thirdparty/glew/include)
include_directories(engine/thirdparty/glm-1.0.1)

# Add Application, build as an executable
include_directories(source)
add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_FILES} "source/Game.h")

add_compile_definitions(GLEW_NO_GLU)
add_subdirectory(engine "${CMAKE_CURRENT_BINARY_DIR}/engine_build")
include_directories(engine/source)

include_directories(engine/thirdparty/stb_image)
include_directories(engine/thirdparty/json)

# Link engine libraries
target_link_libraries(${PROJECT_NAME} 
    Engine
)