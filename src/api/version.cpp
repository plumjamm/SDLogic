//
// Created by Administrator on 2026/12/2.
//

#include <sdlogic/api/version.h>

// 将版本号宏拼接为字符串字面量，保证版本号单一来源
#define SDLOGIC_STR_IMPL(x) #x
#define SDLOGIC_STR(x) SDLOGIC_STR_IMPL(x)

namespace {
constexpr const char* kVersion =
        SDLOGIC_STR(SDLOGIC_VERSION_MAJOR) "."
        SDLOGIC_STR(SDLOGIC_VERSION_MINOR) "."
        SDLOGIC_STR(SDLOGIC_VERSION_PATCH);
}

SDLOGIC_API const char* sdlogicGetVersion() {
    return kVersion;
}