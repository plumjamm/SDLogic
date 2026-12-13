//
// Created by Administrator on 2026/12/2.
//

#ifndef SDLOGIC_TYPES_H
#define SDLOGIC_TYPES_H

#include <algorithm>
#include <cstdint>
#include <type_traits>

namespace sdlogic {

    //坐标点
    struct Point {
        float m_x{};
        float m_y{};

        constexpr Point() = default;
        constexpr Point(const float x, const float y) noexcept : m_x(x), m_y(y) {}
    };

    //大小
    struct Size {
        float m_w{};
        float m_h{};
        constexpr Size() = default;
        constexpr Size(const float w, const float h) noexcept : m_w(w), m_h(h) {}
    };

    //矩形区间
    struct Rect {
        float m_x{};
        float m_y{};
        float m_w{};
        float m_h{};

        constexpr Rect() = default;
        constexpr Rect(const float x, const float y, const float w, const float h) noexcept : m_x(x), m_y(y), m_w(w), m_h(h) {}


        //判断点是否在矩形中（半开区间 [min, max)）
        [[nodiscard]] constexpr bool contains(const Point& p) const noexcept {
            return (p.m_x >= m_x && p.m_x < m_x + m_w && p.m_y >= m_y && p.m_y < m_y + m_h);
        }
        //该矩形是否为空（宽或高 <= 0），空矩形不参与相交/求交/求并的计算
        [[nodiscard]] constexpr bool empty() const noexcept {
            return m_w <= 0.f || m_h <= 0.f;
        }
        //判断两矩形是否相交（半开区间，仅边缘接触不算相交；含空矩形时恒为 false）
        [[nodiscard]] constexpr bool intersects(const Rect& r) const noexcept {
            if (empty() || r.empty()) {
                return false;
            }
            return m_x < r.m_x + r.m_w
                && r.m_x < m_x + m_w
                && m_y < r.m_y + r.m_h
                && r.m_y < m_y + m_h;
        }

        //求两矩形重叠区域；不相交（或含空矩形）时返回零面积矩形
        [[nodiscard]] constexpr Rect intersect(const Rect& r) const noexcept {
            // 含空矩形时直接返回空矩形，避免位置语义含糊
            if (empty() || r.empty()) {
                return {};
            }
            const float left = std::max(m_x, r.m_x);
            const float top = std::max(m_y, r.m_y);
            const float right = std::min(m_x + m_w, r.m_x + r.m_w);
            const float bottom = std::min(m_y + m_h, r.m_y + r.m_h);
            const float w = right > left ? right - left : 0.f;
            const float h = bottom > top ? bottom - top : 0.f;
            return {left, top, w, h};
        }

        //求两矩形的最小包围盒（并集）；优先处理空矩形
        [[nodiscard]] constexpr Rect unite(const Rect& r) const noexcept {
            if (empty()) {
                return r;
            }
            if (r.empty()) {
                return *this;
            }
            const float left = std::min(m_x, r.m_x);
            const float top = std::min(m_y, r.m_y);
            const float right = std::max(m_x + m_w, r.m_x + r.m_w);
            const float bottom = std::max(m_y + m_h, r.m_y + r.m_h);
            return {left, top, right - left, bottom - top};
        }
    };

    //插图数据
    struct Insets {
        float m_top{};
        float m_right{};
        float m_bottom{};
        float m_left{};

        constexpr Insets() = default;
        constexpr Insets(const float top, const float right, const float bottom, const float left) noexcept :m_top(top), m_right(right), m_bottom(bottom),m_left(left) {}
    };

    //采用RGBA8888存储颜色
    struct Color {
        uint8_t m_r{};
        uint8_t m_g{};
        uint8_t m_b{};
        uint8_t m_a{};

        constexpr Color() noexcept = default;
        constexpr Color(const uint8_t r, const uint8_t g, const  uint8_t b, const uint8_t a) noexcept : m_r(r), m_g(g), m_b(b), m_a(a) {}
    };

    template <typename T>
    concept PodType = std::is_trivially_copyable_v<T>;
    static_assert(PodType<Point>);
    static_assert(PodType<Size>);
    static_assert(PodType<Rect>);
    static_assert(PodType<Insets>);
    static_assert(PodType<Color>);
}


#endif //SDLOGIC_TYPES_H