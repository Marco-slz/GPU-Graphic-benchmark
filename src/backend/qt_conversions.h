#pragma once
#include <QString>
#include <string>
#include <type_traits>

template <typename T>
    requires std::is_arithmetic_v<T>
QString toQString(T value)
{
    return QString::number(value);
}

inline QString toQString(const std::string& value)
{
    return QString::fromStdString(value);
}