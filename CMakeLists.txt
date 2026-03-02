cmake_minimum_required(VERSION 3.15)
project(STF VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    # Tek .exe dağıtımı için link flag'lerini ayarla
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /MANIFESTUAC:\"level='requireAdministrator' uiAccess='false'\"")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
endif()

find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

include_directories("C:/vcpkg/installed/x64-windows/include")
link_directories("C:/vcpkg/installed/x64-windows/lib")

set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/imgui")
file(GLOB IMGUI_SOURCES "${IMGUI_DIR}/*.cpp" "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp" "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp")

file(GLOB_RECURSE SRC_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(STF WIN32 ${SRC_SOURCES} ${IMGUI_SOURCES} resources/resources.rc)

target_include_directories(STF PRIVATE ${CMAKE_SOURCE_DIR}/src ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(STF PRIVATE glfw OpenGL::GL)

if(WIN32)
    target_link_libraries(STF PRIVATE opengl32 gdi32 Psapi dwmapi)
endif()

set_target_properties(STF PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")

if(MSVC)
    # C runtime'ı bu target için statik linkle (/MT)
    set_property(TARGET STF PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
