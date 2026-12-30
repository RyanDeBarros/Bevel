#pragma once

#include "core/math/vector.hpp"

class QTransform;

namespace bevel
{

template<typename T, BDimension Rows, BDimension Cols>
class BMat
{
    static_assert(Cols >= 1 && Cols <= 4);

    using ColVector = BVec<T, Rows>;

    ColVector m_mat[Cols];

public:
    BMat()
    {
        std::fill_n(m_mat, Cols, ColVector{});
    }

    BMat(std::initializer_list<ColVector> list)
    {
        if (list.size() > static_cast<size_t>(Cols))
            throw std::runtime_error("BMat initializer list is too long");

        BDimension i = 0;
        for (auto it = list.begin(); it != list.end(); ++it)
            m_mat[i++] = ColVector(*it);

        while (i < Cols)
            m_mat[i++] = ColVector{};
    }

    BMat(T v0) requires(Cols == 1)
    {
        m_mat[0] = std::move(v0);
    }

    BMat(T v0, T v1) requires(Cols == 2)
    {
        m_mat[0] = std::move(v0);
        m_mat[1] = std::move(v1);
    }

    BMat(T v0, T v1, T v2) requires(Cols == 3)
    {
        m_mat[0] = std::move(v0);
        m_mat[1] = std::move(v1);
        m_mat[2] = std::move(v2);
    }

    BMat(T v0, T v1, T v2, T v3) requires(Cols == 4)
    {
        m_mat[0] = std::move(v0);
        m_mat[1] = std::move(v1);
        m_mat[2] = std::move(v2);
        m_mat[3] = std::move(v3);
    }

    BMat(const BMat& o)
    {
        for (BDimension i = 0; i < Cols; ++i)
            m_mat[i] = o.m_mat[i];
    }

    BMat(BMat&& o) noexcept
    {
        for (BDimension i = 0; i < Cols; ++i)
            m_mat[i] = o.m_mat[i];
    }

    BMat& operator=(const BMat& o)
    {
        if (this != &o)
        {
            for (BDimension i = 0; i < Cols; ++i)
                m_mat[i] = o.m_mat[i];
        }

        return *this;
    }

    BMat& operator=(BMat&& o) noexcept
    {
        if (this != &o)
        {
            for (BDimension i = 0; i < Cols; ++i)
                m_mat[i] = o.m_mat[i];
        }

        return *this;
    }

    const ColVector& operator[](BDimension i) const
    {
        if (i < Cols)
            return m_mat[i];
        else
            throw std::runtime_error("BMat[] out of range");
    }

    ColVector& operator[](BDimension i)
    {
        if (i < Cols)
            return m_mat[i];
        else
            throw std::runtime_error("BMat[] out of range");
    }

    BMat operator+(const BMat& o) const
    {
        BMat result = *this;
        for (BDimension i = 0; i < Cols; ++i)
            result.m_vec[i] += o.m_vec[i];
        return result;
    }

    BMat operator-(const BMat& o) const
    {
        BMat result = *this;
        for (BDimension i = 0; i < Cols; ++i)
            result.m_vec[i] -= o.m_vec[i];
        return result;
    }

    template<BDimension OtherCols>
    BMat<T, Rows, OtherCols> operator*(const BMat<T, Cols, OtherCols>& o) const
    {
        BMat<T, Rows, OtherCols> result;
        for (BDimension i = 0; i < Rows; ++i)
        {
            for (BDimension j = 0; j < OtherCols; ++j)
            {
                T& output = result.m_mat[j][i];
                for (BDimension k = 0; k < Cols; ++k)
                    output += m_mat[k][i] * o.m_mat[j][k];
            }
        }
        return result;
    }

    template<typename U>
    BMat<multiplication_result_t<T, U>, Rows, Cols> operator*(U scalar) const
    {
        BMat<multiplication_result_t<T, U>, Rows, Cols> result;
        for (BDimension i = 0; i < Cols; ++i)
            result.m_mat[i] = m_mat[i] * scalar;
        return result;
    }

    template<typename U>
    BMat<division_result_t<T, U>, Rows, Cols> operator/(U scalar) const
    {
        BMat<division_result_t<T, U>, Rows, Cols> result;
        for (BDimension i = 0; i < Cols; ++i)
            result.m_mat[i] = m_mat[i] / scalar;
        return result;
    }

    BMat operator+() const
    {
        return *this;
    }

    BMat operator-() const
    {
        BMat result = *this;
        for (BDimension i = 0; i < Cols; ++i)
            result.m_mat[i] = -result.m_mat[i];
        return result;
    }

    ColVector operator*(const BVec<T, Cols>& o) const
    {
        ColVector result;
        for (BDimension j = 0; j < Rows; ++j)
        {
            T& output = result[j];

            for (BDimension i = 0; i < Cols; ++i)
                output += m_mat[i][j] * o[i];
        }
        return result;
    }

    BMat<T, Cols, Rows> transpose() const
    {
        BMat<T, Cols, Rows> result;
        for (BDimension i = 0; i < Cols; ++i)
        {
            for (BDimension j = 0; j < Rows; ++j)
                result.m_mat[j][i] = m_mat[i][j];
        }
        return result;
    }
};

template<typename T, BDimension Rows, BDimension Cols, typename U>
inline auto operator*(U scalar, const BMat<T, Rows, Cols>& mat)
{
    return mat * scalar;
}

using BMat2x2 = BMat<float, 2, 2>;
using BMat3x3 = BMat<float, 3, 3>;

extern BMat3x3 translationMatrix3x3(BVec2 translation);
extern BMat3x3 rotationMatrix3x3(float rotation);
extern BMat3x3 scaleMatrix3x3(BVec2 scale);

extern QTransform convertTransform(const BMat3x3& matrix);

} // namespace bevel
