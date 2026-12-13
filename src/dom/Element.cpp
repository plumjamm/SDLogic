//
// Created by Administrator on 2026/12/12.
//

#include <utility>

#include "../../include/sdlogic/dom/Element.h"

void sdlogic::Element::attachChild(Element &child) {
    child.parent(this);
}

sdlogic::Element::Element(std::string name) {
    m_name = std::move(name);
    m_parent = nullptr;
}

sdlogic::Element::Element(std::string name, std::string id, std::string text) {
    m_name = std::move(name);
    m_parent = nullptr;
    m_id = std::move(id);
    m_text = std::move(text);
}

sdlogic::Element::~Element() = default;

void sdlogic::Element::parent(Element *parent) {
    m_parent = parent;
}

const std::string & sdlogic::Element::name() const {
    return m_name;
}

const std::string & sdlogic::Element::id() const {
    return m_id;
}

const std::string & sdlogic::Element::text() const {
    return m_text;
}

void sdlogic::Element::id(std::string id) {
    m_id = std::move(id);
}

void sdlogic::Element::text(std::string text) {
    m_text = std::move(text);
}

sdlogic::Element * sdlogic::Element::parent() const {
    return m_parent;
}

const std::vector<std::unique_ptr<sdlogic::Element>> & sdlogic::Element::children() const {
    return m_children;
}

void sdlogic::Element::appendChild(std::unique_ptr<Element> child) {
    if (!child) return;
    attachChild(*child);
    m_children.emplace_back(std::move(child));
}

std::size_t sdlogic::Element::childCount() const {
    return m_children.size();
}

bool sdlogic::Element::hasChild() const {
    return (!m_children.empty());
}

std::unique_ptr<sdlogic::Element> sdlogic::Element::removeChild(std::string_view key) {
    for (auto it = m_children.begin(); it != m_children.end(); ++it) {
        if ((*it)->id() == key || (*it)->name() == key) {
            std::unique_ptr<Element> removed = std::move(*it);
            m_children.erase(it);
            removed->parent(nullptr);
            return removed;
        }
    }
    return nullptr; //此处没找到对应id或名字的内容
}

const sdlogic::Element *sdlogic::Element::findByName(const std::string &name) const {
    //检查是否是此节点
    if (m_name == name) return this;
    //递归查找
    for (auto & child : m_children) {
        if (const auto found = child->findByName(name)) return found;
    }
    return nullptr;
}

const sdlogic::Element * sdlogic::Element::findById(const std::string &id) const {
    //检查是否是此节点
    if (m_id == id) return this;
    //递归查找
    for (auto & child : m_children) {
        if (const auto found = child->findById(id)) return found;
    }
    return nullptr;
}

sdlogic::Element * sdlogic::Element::findByName(const std::string &name) {
    //检查是否是此节点
    if (m_name == name) return this;
    //递归查找
    for (const auto & child : m_children) {
        if (const auto found = child->findByName(name)) return found;
    }
    return nullptr;
}

sdlogic::Element * sdlogic::Element::findById(const std::string &id) {
    //检查是否是此节点
    if (m_id == id) return this;
    //递归查找
    for (const auto & child : m_children) {
        if (const auto found = child->findById(id)) return found;
    }
    return nullptr;
}
