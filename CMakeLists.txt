cmake_minimum_required(VERSION 3.25)
project(sdlogic)

set(CMAKE_CXX_STANDARD 20)

# ==================== SDL3 依赖 ====================
# SDL_lib/SDL3 = SDL3-devel-3.4.2-mingw；仅库内部使用，PRIVATE 链接不向使用方泄漏头文件
set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/SDL_lib")
find_package(SDL3 REQUIRED)

# ==================== 库：sdlogic（共享库 DLL）====================
add_library(sdlogic SHARED
        src/api/version.cpp
        include/sdlogic/api/types.h
        src/dom/Element.cpp
        include/sdlogic/dom/Element.h
        include/sdlogic/dom/ElementFwd.h
        include/sdlogic/css/Selector.h
        include/sdlogic/css/PropertyValue.h
        include/sdlogic/css/Rule.h
        include/sdlogic/css/Parser.h
        src/css/Parser.cpp
        src/css/PropertyValue.cpp
        src/css/Rule.cpp
        src/css/Selector.cpp
)

target_include_directories(sdlogic PUBLIC "${CMAKE_SOURCE_DIR}/include")
target_compile_definitions(sdlogic PRIVATE SDLOGIC_BUILD_SHARED)
# DLL 命名去掉 MinGW 默认 "lib" 前缀，输出 sdlogic.dll（与 SDL3.dll 风格一致）
set_target_properties(sdlogic PROPERTIES PREFIX "")
target_link_libraries(sdlogic PRIVATE SDL3::SDL3)

# ==================== 演示可执行 ====================
add_executable(sdlogic_demo
        examples/demo.cpp)
target_link_libraries(sdlogic_demo PRIVATE sdlogic)

# ==================== 测试可执行 ====================
add_executable(sdlogic_test
        tests/test_main.cpp
)
target_link_libraries(sdlogic_test PRIVATE sdlogic)

# ==================== 运行时 DLL 自动拷贝 ====================
# 开发期：把库 DLL 与 SDL3.dll 拷贝到各可执行文件输出目录，避免运行时缺 DLL
set(SDL3_DLL_PATH "${CMAKE_SOURCE_DIR}/SDL_lib/SDL3/x86_64-w64-mingw32/bin/SDL3.dll")

foreach(tgt sdlogic_demo sdlogic_test)
    add_custom_command(TARGET ${tgt} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:sdlogic>"
            "$<TARGET_FILE_DIR:${tgt}>"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${SDL3_DLL_PATH}"
            "$<TARGET_FILE_DIR:${tgt}>")
endforeach()