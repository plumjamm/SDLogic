R#ifndef SDLOGIC_PROPERTYVALUE_H
#define SDLOGIC_PROPERTYVALUE_H

#include <sdlogic/api/types.h>

namespace sdlogic {

// CSS 属性值的类型标签
enum class ValueType { Color, Insets, Length };

// 能容纳 颜色|内边距|长度 其中一种类型化的 CSS 属性值的容器。
class PropertyValue {
    public:
        //构造并返回对应类型的值
        static PropertyValue color(const Color& color);
        static PropertyValue insets(const Insets& insets);
        static PropertyValue length(float length);

        // 查询当前类型
        [[nodiscard]] ValueType kind() const;
        // 取出对应值（调用前应先判断 kind() 匹配）
        [[nodiscard]] const Color& getColor() const;
        [[nodiscard]] const Insets& getInsets() const;
        [[nodiscard]] float getLength() const;

    private:
        ValueType m_kind{ValueType::Length};
        Color m_color{};
        Insets m_insets{};
        float m_length{};
};

}

#endif //SDLOGIC_PROPERTYVALUE_H