//
// Created by Administrator on 2026/12/2.
//

#ifndef SDLOGIC_EXPORT_H
#define SDLOGIC_EXPORT_H

// 版本号占位（M8 发布时启用完整版本管理）
#define SDLOGIC_VERSION_MAJOR 0
#define SDLOGIC_VERSION_MINOR 1
#define SDLOGIC_VERSION_PATCH 0

// 公共 API 导出宏：
//  构建库时 CMake 注入 SDLOGIC_BUILD_SHARED → dllexport
//  使用方（demo/test/外部）未定义该宏          → dllimport
//  非 Windows 平台自动退化为空
#if defined(_WIN32) && !defined(SDLOGIC_STATIC)
#  if defined(SDLOGIC_BUILD_SHARED)
#    define SDLOGIC_API __declspec(dllexport)
#  else
#    define SDLOGIC_API __declspec(dllimport)
#  endif
#else
#  define SDLOGIC_API
#endif

#endif //SDLOGIC_EXPORT_H