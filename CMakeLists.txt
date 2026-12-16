cmake_minimum_required(VERSION 3.15)
project(Prism)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib")
set(PRJ_DIR "${CMAKE_CURRENT_SOURCE_DIR}/project")
set(VULKAN_SDK_DIR "C:/VulkanSDK/1.4.357.0")


add_custom_command(
    OUTPUT ${SRC_DIR}/compiled.cpp
    COMMAND Python3::Interpreter c:/Users/burki/PycharmProjects/PythonProject/main.py
    
    DEPENDS "C:/Users/burki/Desktop/Prism/src/main.cpp"
    COMMENT "PRISM BUILDER STARTING"
    VERBATIM
)

add_executable(${PROJECT_NAME} ${SRC_DIR}/main.cpp ${SRC_DIR}/sources/window.cpp ${SRC_DIR}/sources/registry.cpp ${SRC_DIR}/sources/loader.cpp ${SRC_DIR}/sources/file.cpp ${SRC_DIR}/sources/chunkArray.cpp ${SRC_DIR}/sources/chunkArray.cpp ${SRC_DIR}/sources/graphicsAPI/shader.cpp ${SRC_DIR}/sources/graphicsAPI/graphicsLibrary.cpp ${SRC_DIR}/sources/graphicsAPI/vkutils/vkSource.cpp)

# glad
add_library(glad STATIC ${LIB_DIR}/glad/src/glad.c)
target_include_directories(glad PUBLIC ${LIB_DIR}/glad/include)
target_link_libraries(${PROJECT_NAME} PRIVATE glad)

# stb_image
target_include_directories(${PROJECT_NAME} PUBLIC ${LIB_DIR}/stb/include)

# Vulkan & SPIRV-Cross (Классическое подключение через пути)
target_include_directories(${PROJECT_NAME} PUBLIC ${VULKAN_SDK_DIR}/Include)
target_link_directories(${PROJECT_NAME} PUBLIC ${VULKAN_SDK_DIR}/Lib)
target_link_libraries(${PROJECT_NAME} PUBLIC 
    SDL3 
    vulkan-1
    spirv-cross-core
    spirv-cross-glsl
    spirv-cross-cpp
)

# glm, json, engine
target_include_directories(${PROJECT_NAME} PUBLIC ${LIB_DIR}/glm/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${LIB_DIR}/json/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:RelWithDebInfo>:/Od>)
#target_compile_options(${PROJECT_NAME} PRIVATE /showIncludes)

if (APPLE)
    message(STATUS "Platform is Apple")
    add_compile_definitions(PLATFORM_APPLE)
endif ()

if (WIN32)
    message(STATUS "Platform is Windows")
    add_compile_definitions(PLATFORM_WINDOWS)
endif ()