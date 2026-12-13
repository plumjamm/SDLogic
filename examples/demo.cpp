#include <sdlogic/api/version.h>

#include <iostream>

// M0 最小验证链路：dllimport + 运行时 DLL 自动拷贝是否生效
int main() {
    std::cout << "sdlogic version: " << sdlogicGetVersion() << std::endl;
    return 0;
}
