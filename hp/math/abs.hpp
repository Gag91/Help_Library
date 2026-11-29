#pragma once

#include "hp/math/make.hpp"

namespace hp {

    // ----- Absolute value
    template <typename T>
    [[nodiscard]] T abs(T a) {
        return hp::math::make::positive(a);
    }
} // namespace hp