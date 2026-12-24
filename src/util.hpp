#pragma once

namespace util {

template<typename T>
struct vec2 {
    T x;
    T y;
};

template <typename T, typename U>
constexpr T ceil_div(T a, U b) {
    return (a + b - 1) / b;
}

}