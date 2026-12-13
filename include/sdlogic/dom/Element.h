//
// Created by Administrator on 2026/12/12.
//

#ifndef SDLOGIC_ELEMENT_H
#define SDLOGIC_ELEMENT_H

#include <memory>
#include <string>
#include <vector>
#include <string_view>
#include <cstddef>
#include <sdlogic/api/export.h>

namespace sdlogic {
    class SDLOGIC_API Element {
        private:
            std::string m_name;
            std::string m_id;
            std::string m_text;
            Element* m_parent{}; //父节点
            std::vector<std::unique_ptr<Element>> m_children; //子节点容器
            //把子节点的parent指向本节点
            void attachChild(Element& child);
        public:
            explicit Element(std::string name);
            Element(std::string name, std::string id, std::string text);
            ~Element();
            Element(const Element&) = delete;
            Element(Element&&) = default;

            //访问器
            [[nodiscard]] const std::string& name() const;
            [[nodiscard]] const std::string& id() const;
            [[nodiscard]] const std::string& text() const;
            void id(std::string id);
            void text(std::string text);

            //父节点与子节点的访问器
            [[nodiscard]] Element* parent() const;
            void parent(Element* parent);
            [[nodiscard]] const std::vector<std::unique_ptr<Element>>& children() const;
            //操作子节点
            /**
             * 合并child节点 使其为当前节点的子节点
             * @param child 被合并的child
             */
            void appendChild(std::unique_ptr<Element> child);
            /**
             * @return 当前节点的子节点数量
             */
            [[nodiscard]] std::size_t childCount() const;
            /**
             * @return 查看是否有子节点
             */
            [[nodiscard]] bool hasChild() const;
            /**
             * 按 name 或 id 移除一个子节点并把所有权还给调用者，未找到返回 nullptr
             * @param key 需要搜索的id
             * @return 子节点的指针
             */
            std::unique_ptr<Element> removeChild(std::string_view key);

            //查找操作 DFS
            /**
             * 先查找自身是否满足name的条件 在递归查找子树中的内容
             * @param name 需要查找的名字
             * @return 返回子节点的指针
             */
            [[nodiscard]] const Element *findByName(const std::string &name) const;
            /**
             * 先查找自身是否满足id的条件 在递归查找子树中的内容
             * @param id 需要查找的id
             * @return 返回子节点的指针
             */
            [[nodiscard]] const Element* findById(const std::string& id) const;

            /**
             * 先查找自身是否满足name的条件 在递归查找子树中的内容 此函数为返回可修改指针
             * @param name 需要查找的名字
             * @return 返回子节点的指针
             */
            [[nodiscard]] Element *findByName(const std::string& name);

            /**
             * 先查找自身是否满足id的条件 在递归查找子树中的内容 此函数为返回可修改指针
             * @param id 需要查找的id
             * @return 返回子节点的指针
             */
            [[nodiscard]] Element *findById(const std::string& id);
    };
}
#endif //SDLOGIC_ELEMENT_H