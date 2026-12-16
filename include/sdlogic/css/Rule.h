#ifndef SDLOGIC_RULE_H
#define SDLOGIC_RULE_H

#include <map>
#include <string>

#include <sdlogic/css/Selector.h>
#include <sdlogic/css/PropertyValue.h>

namespace sdlogic {

// 一个选择器 + 一组属性值
struct Rule {
    Selector m_selector;
    std::map<std::string, PropertyValue> m_properties;

    Rule();
};

}

#endif //SDLOGIC_RULE_H