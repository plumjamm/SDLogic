#include "sdlogic/css/Selector.h"

sdlogic::Selector::Selector() = default;

sdlogic::Selector::Selector(std::string tag, std::string id, std::vector<std::string> classes) {
    m_tag = std::move(tag);
    m_id = std::move(id);
    m_classes = std::move(classes);
}
