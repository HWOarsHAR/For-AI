cmake_minimum_required(VERSION 3.16)
project(MatrixSwapApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Try Qt6 first, then fallback to Qt5
set(QT_REQUIRED_COMPONENTS Widgets)
find_package(Qt6 QUIET COMPONENTS ${QT_REQUIRED_COMPONENTS})
if (Qt6_FOUND)
  message(STATUS "Using Qt6")
  set(QT_PACKAGE Qt6)
  set(QT_LIBS Qt6::Widgets)
else()
  find_package(Qt5 REQUIRED COMPONENTS ${QT_REQUIRED_COMPONENTS})
  message(STATUS "Using Qt5")
  set(QT_PACKAGE Qt5)
  set(QT_LIBS Qt5::Widgets)
endif()

# Sources
file(GLOB SRC_FILES CONFIGURE_DEPENDS
  src/*.cpp
  src/*.h
)

add_executable(MatrixSwapApp ${SRC_FILES})

target_link_libraries(MatrixSwapApp PRIVATE ${QT_LIBS})

target_include_directories(MatrixSwapApp PRIVATE src)

# Enable high DPI on supported platforms
if (WIN32)
  target_compile_definitions(MatrixSwapApp PRIVATE "NOMINMAX" "WIN32_LEAN_AND_MEAN")
endif()

# For macOS bundle
if (APPLE)
  set_target_properties(MatrixSwapApp PROPERTIES MACOSX_BUNDLE TRUE)
endif()
