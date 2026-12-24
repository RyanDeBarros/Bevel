#pragma once

#include <cmath>

namespace bevel
{

using BDimension = unsigned char;

template<typename T>
const T& min(const T& a, const T& b)
{
    return std::min(a, b);
}

template<typename T>
const T& max(const T& a, const T& b)
{
    return std::max(a, b);
}

template<typename T>
T cos(const T& x)
{
    return static_cast<T>(std::cos(x));
}

template<typename T>
T sin(const T& x)
{
    return static_cast<T>(std::sin(x));
}

template<typename T>
T sqrt(const T& x)
{
    return static_cast<T>(std::sqrt(x));
}

template<typename T, typename U>
using multiplication_result_t = decltype(std::declval<T>() * std::declval<U>());

template<typename T, typename U>
using division_result_t = decltype(std::declval<T>() / std::declval<U>());

} // namespace bevel
