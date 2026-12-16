#include "sdlogic/css/PropertyValue.h"

sdlogic::PropertyValue sdlogic::PropertyValue::color(const Color &color) {
    PropertyValue propertyValue;
    propertyValue.m_kind = ValueType::Color;
    propertyValue.m_color = color;
    return propertyValue;
}

sdlogic::PropertyValue sdlogic::PropertyValue::insets(const Insets &insets) {
    PropertyValue propertyValue;
    propertyValue.m_kind = ValueType::Insets;
    propertyValue.m_insets = insets;
    return propertyValue;
}

sdlogic::PropertyValue sdlogic::PropertyValue::length(float length) {
    PropertyValue propertyValue;
    propertyValue.m_kind = ValueType::Length;
    propertyValue.m_length = length;
    return propertyValue;
}

sdlogic::ValueType sdlogic::PropertyValue::kind() const {
    return m_kind;
}

const sdlogic::Color & sdlogic::PropertyValue::getColor() const {
    return m_color;
}

const sdlogic::Insets & sdlogic::PropertyValue::getInsets() const {
    return m_insets;
}

float sdlogic::PropertyValue::getLength() const {
    return m_length;
}
