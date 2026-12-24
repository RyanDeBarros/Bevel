#pragma once

#include <core/math/common.hpp>

#include <stdexcept>

namespace bevel
{

template<typename T, BDimension N>
class BVec
{
    static_assert(N >= 1 && N <= 4);

    T m_vec[N];

public:
    BVec()
    {
        std::fill_n(m_vec, N, T{});
    }

    BVec(std::initializer_list<T> list)
    {
        if (list.size() > static_cast<size_t>(N))
            throw std::runtime_error("BVec initializer list is too long");

        BDimension i = 0;
        for (auto it = list.begin(); it != list.end(); ++it)
            m_vec[i++] = *it;

        while (i < N)
            m_vec[i++] = T{};
    }

    BVec(T x) requires(N == 1)
    {
        m_vec[0] = std::move(x);
    }

    BVec(T x, T y) requires(N == 2)
    {
        m_vec[0] = std::move(x);
        m_vec[1] = std::move(y);
    }

    BVec(T x, T y, T z) requires(N == 3)
    {
        m_vec[0] = std::move(x);
        m_vec[1] = std::move(y);
        m_vec[2] = std::move(z);
    }

    BVec(T x, T y, T z, T w) requires(N == 4)
    {
        m_vec[0] = std::move(x);
        m_vec[1] = std::move(y);
        m_vec[2] = std::move(z);
        m_vec[3] = std::move(w);
    }

    BVec(const BVec& o)
    {
        for (BDimension i = 0; i < N; ++i)
            m_vec[i] = o.m_vec[i];
    }

    BVec(BVec&& o) noexcept
    {
        for (BDimension i = 0; i < N; ++i)
            m_vec[i] = o.m_vec[i];
    }

    BVec& operator=(const BVec& o)
    {
        if (this != &o)
        {
            for (BDimension i = 0; i < N; ++i)
                m_vec[i] = o.m_vec[i];
        }

        return *this;
    }

    BVec& operator=(BVec&& o) noexcept
    {
        if (this != &o)
        {
            for (BDimension i = 0; i < N; ++i)
                m_vec[i] = o.m_vec[i];
        }

        return *this;
    }

    static constexpr BDimension dimension()
    {
        return N;
    }

    T operator[](BDimension i) const
    {
        if (i < N)
            return m_vec[i];
        else
            throw std::runtime_error("BVec[] out of range");
    }

    T& operator[](BDimension i)
    {
        if (i < N)
            return m_vec[i];
        else
            throw std::runtime_error("BVec[] out of range");
    }

    BVec operator+(const BVec& o) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] += o.m_vec[i];
        return result;
    }

    BVec operator-(const BVec& o) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] -= o.m_vec[i];
        return result;
    }

    BVec operator*(const BVec& o) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] *= o.m_vec[i];
        return result;
    }

    BVec operator*(T scalar) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] *= scalar;
        return result;
    }

    BVec operator/(const BVec& o) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] /= o.m_vec[i];
        return result;
    }

    BVec operator/(T scalar) const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] /= scalar;
        return result;
    }

    BVec operator+() const
    {
        return *this;
    }

    BVec operator-() const
    {
        BVec result = *this;
        for (BDimension i = 0; i < N; ++i)
            result.m_vec[i] = -result.m_vec[i];
        return result;
    }

    BVec dot(const BVec& o) const
    {
        T result{};
        for (BDimension i = 0; i < N; ++i)
            result += m_vec[i] * o.m_vec[i];
        return result;
    }

    T x() const requires (N >= 1)
    {
        return m_vec[0];
    }

    T& x() requires (N >= 1)
    {
        return m_vec[0];
    }

    T y() const requires (N >= 2)
    {
        return m_vec[1];
    }

    T& y() requires (N >= 2)
    {
        return m_vec[1];
    }

    T z() const requires (N >= 3)
    {
        return m_vec[2];
    }

    T& z() requires (N >= 3)
    {
        return m_vec[2];
    }

    T w() const requires (N >= 4)
    {
        return m_vec[3];
    }

    T& w() requires (N >= 4)
    {
        return m_vec[3];
    }

    T lengthSquared() const
    {
        T len{};
        for (BDimension i = 0; i < N; ++i)
            len += m_vec[i] * m_vec[i];
        return len;
    }

    T length() const
    {
        return sqrt(lengthSquared());
    }
};

using BVec2 = BVec<float, 2>;
using BIVec2 = BVec<int, 2>;

} // namespace bevel
