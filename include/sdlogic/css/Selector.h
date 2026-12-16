#ifndef SDLOGIC_SELECTOR_H
#define SDLOGIC_SELECTOR_H

#include <string>
#include <vector>

namespace sdlogic {

// 选择器相关的数据：标签 / #id / .class
struct Selector {
    std::string m_tag; //标签
    std::string m_id; //#id
    std::vector<std::string> m_classes; //.class

    Selector();
    Selector(std::string tag, std::string id, std::vector<std::string> classes);
};

}

#endif //SDLOGIC_SELECTOR_H