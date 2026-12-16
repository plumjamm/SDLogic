//
// Created by Administrator on 2026/12/2.
//
// M1：Rect 几何运算（intersects / intersect / unite / empty）单元测试

#include <sdlogic/api/types.h>
#include <sdlogic/dom/Element.h>

#include <cassert>
#include <cstdio>
#include <memory>

namespace {

int g_failed = 0;

#define CHECK(expr)                                                        \
    do {                                                                   \
        if (!(expr)) {                                                     \
            ++g_failed;                                                    \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr); \
        }                                                                  \
    } while (0)

// 浮点矩形几乎相等比较
constexpr float kEps = 1e-5f;
bool nearlyEq(const sdlogic::Rect& a, const sdlogic::Rect& b) {
    return a.m_x - b.m_x < kEps && b.m_x - a.m_x < kEps
        && a.m_y - b.m_y < kEps && b.m_y - a.m_y < kEps
        && a.m_w - b.m_w < kEps && b.m_w - a.m_w < kEps
        && a.m_h - b.m_h < kEps && b.m_h - a.m_h < kEps;
}

void testEmpty() {
    CHECK(!sdlogic::Rect(0, 0, 10, 10).empty());
    CHECK(sdlogic::Rect(0, 0, 0, 10).empty());
    CHECK(sdlogic::Rect(0, 0, 10, 0).empty());
    CHECK(sdlogic::Rect(0, 0, -1, 10).empty());
}

void testIntersects() {
    using sdlogic::Rect;

    // 完全重叠
    CHECK(Rect(0, 0, 10, 10).intersects(Rect(0, 0, 10, 10)));
    // 部分重叠
    CHECK(Rect(0, 0, 10, 10).intersects(Rect(5, 5, 10, 10)));
    // 仅边缘接触（半开区间）不算相交
    CHECK(!Rect(0, 0, 10, 10).intersects(Rect(10, 0, 10, 10)));
    // 完全分离
    CHECK(!Rect(0, 0, 5, 5).intersects(Rect(100, 100, 5, 5)));
    // 包含关系
    CHECK(Rect(0, 0, 20, 20).intersects(Rect(5, 5, 5, 5)));
    // 含空矩形 → false
    CHECK(!Rect(0, 0, 0, 10).intersects(Rect(0, 0, 10, 10)));
    CHECK(!Rect(0, 0, 10, 10).intersects(Rect(0, 0, 0, 10)));
}

void testIntersect() {
    using sdlogic::Rect;

    // 部分重叠
    CHECK(nearlyEq(Rect(0, 0, 10, 10).intersect(Rect(5, 5, 10, 10)), Rect(5, 5, 5, 5)));
    // 全包含 → 结果为被包含矩形
    CHECK(nearlyEq(Rect(0, 0, 20, 20).intersect(Rect(5, 5, 5, 5)), Rect(5, 5, 5, 5)));
    // 不相交 → 零面积（结果为空矩形，位置取另一矩形左边界）
    const auto disjoint = Rect(0, 0, 10, 10).intersect(Rect(20, 0, 10, 10));
    CHECK(disjoint.empty());
    CHECK(nearlyEq(disjoint, Rect(20, 0, 0, 10)));
    // 边缘接触 → 零面积
    CHECK(nearlyEq(Rect(0, 0, 10, 10).intersect(Rect(10, 0, 10, 10)), Rect(10, 0, 0, 10)));
    // 含空矩形
    CHECK(nearlyEq(Rect(0, 0, 10, 10).intersect(Rect(0, 0, 0, 5)), Rect(0, 0, 0, 0)));

    // 自身求交不变
    const Rect self(1, 2, 3, 4);
    CHECK(nearlyEq(self.intersect(self), self));
}

void testUnite() {
    using sdlogic::Rect;

    // 分离矩形 → 包围盒
    CHECK(nearlyEq(Rect(0, 0, 5, 5).unite(Rect(10, 10, 5, 5)), Rect(0, 0, 15, 15)));
    // 重叠 → 包围盒
    CHECK(nearlyEq(Rect(0, 0, 10, 10).unite(Rect(5, 5, 10, 10)), Rect(0, 0, 15, 15)));
    // 空矩形忽略
    CHECK(nearlyEq(Rect(0, 0, 10, 10).unite(sdlogic::Rect{}), Rect(0, 0, 10, 10)));
    CHECK(nearlyEq(sdlogic::Rect{}.unite(Rect(0, 0, 10, 10)), Rect(0, 0, 10, 10)));
}

} // namespace

namespace {

using sdlogic::Element;

// 构造一棵 3 层树：
//   root(name=root, id=r0)
//   ├─ child1(name=child1)
//   │   └─ grand(name=grand, id=g1)
//   └─ child2(name=child2, id=c2, text=text2)
std::unique_ptr<Element> makeTree() {
    auto root = std::make_unique<Element>("root", "r0", "");
    auto child1 = std::make_unique<Element>("child1", "", "");
    auto child2 = std::make_unique<Element>("child2", "c2", "text2");
    auto grand = std::make_unique<Element>("grand", "g1", "");

    child1->appendChild(std::move(grand));
    root->appendChild(std::move(child1));
    root->appendChild(std::move(child2));
    return root;
}

void testElementBasic() {
    Element e("div");
    CHECK(e.getName() == "div");
    CHECK(e.getId().empty());
    CHECK(e.getParent() == nullptr);
    CHECK(!e.hasChild());
    CHECK(e.getChildCount() == 0);
}

void testAppendAndTraverse() {
    auto root = makeTree();
    CHECK(root->hasChild());
    CHECK(root->getChildCount() == 2);
    // 子>父观察链
    CHECK(root->getChildren()[0]->getParent() == root.get());
    // 所有权转移：root 独占子树；child1 有一个孙节点
    CHECK(root->getChildren()[0]->hasChild());
    CHECK(root->getChildren()[0]->getChildCount() == 1);
}

void testFind() {
    auto root = makeTree();

    // 非 const 查找（返回 Element*）
    CHECK(root->findByName("root") == root.get());
    CHECK(root->findByName("child1") == root->getChildren()[0].get());
    CHECK(root->findByName("grand") != nullptr);
    CHECK(root->findByName("grand")->getParent()->getName() == "child1");
    CHECK(root->findByName("child2")->getId() == "c2");
    CHECK(root->findByName("nope") == nullptr);

    // const 查找（返回 const Element*）
    const Element* croot = root.get();
    CHECK(croot->findByName("grand") != nullptr);
    CHECK(croot->findByName("nope") == nullptr);

    // id 查找
    CHECK(root->findById("r0") == root.get());
    CHECK(root->findById("g1")->getName() == "grand");
    CHECK(root->findById("nope") == nullptr);
}

void testSetIdText() {
    Element e("div");
    e.id("my-id");
    e.text("hello");
    CHECK(e.getId() == "my-id");
    CHECK(e.getText() == "hello");
}

void testRemoveChild() {
    auto root = makeTree();
    CHECK(root->getChildCount() == 2);

    auto removed = root->removeChild("c2"); // 按 id 移除 child2
    CHECK(removed != nullptr);
    CHECK(removed->getId() == "c2");
    CHECK(removed->getParent() == nullptr);   // 已解除父关联
    CHECK(root->getChildCount() == 1);

    // 再移除同 key → 找不到
    CHECK(root->removeChild("c2") == nullptr);
    // 移除后该节点由调用者持有，可继续使用
    CHECK(removed->getName() == "child2");
}

// 生命周期：根销毁后子树随 之析构（所有权闭环）。
// 此处无法直接断言被销毁节点，但配合地址/消毒工具可捕获泄漏与悬垂。
void testLifecycle() {
    auto root = makeTree();
    Element* grand = root->findById("g1");
    CHECK(grand != nullptr);
    root.reset();
    (void)grand; // 悬垂指针，仅用于配合工具检查，不解引用
}

} // namespace

int main() {
    testEmpty();
    testIntersects();
    testIntersect();
    testUnite();
    testElementBasic();
    testAppendAndTraverse();
    testFind();
    testSetIdText();
    testRemoveChild();
    testLifecycle();

    if (g_failed == 0) {
        std::printf("M1 Rect + M2 Element tests: all passed\n");
        return 0;
    }
    std::fprintf(stderr, "tests: %d FAILED\n", g_failed);
    return 1;
}