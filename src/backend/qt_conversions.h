#pragma once

#include <QVariant>
#include <type_traits>

template <typename To, typename From>
To convertValue(const From& value) {
    if constexpr (std::is_same_v<To, QVariant>) {
        return QVariant::fromValue(value);
    } else {
        return value.template value<To>();
    }
}