#include "core/math/matrix.hpp"

#include <QTransform>

namespace bevel
{

BMat3x3 translationMatrix3x3(BVec2 translation)
{
    return { { 1.f, 0.f, 0.f }, { 0.f, 1.f, 0.f }, { translation.x(), translation.y(), 1.f } };
}

BMat3x3 rotationMatrix3x3(float rotation)
{
    const float cosValue = cos(rotation);
    const float sinValue = sin(rotation);
    return { { cosValue, sinValue, 0.f }, { -sinValue, cosValue, 0.f }, { 0.f, 0.f, 1.f } };
}

BMat3x3 scaleMatrix3x3(BVec2 scale)
{
    return { { scale.x(), 0.f, 0.f }, { 0.f, scale.y(), 0.f }, { 0.f, 0.f, 1.f } };
}

QTransform convertTransform(const BMat3x3& matrix)
{
    return QTransform(
        matrix[0][0],
        matrix[0][1],
        matrix[0][2],
        matrix[1][0],
        matrix[1][1],
        matrix[1][2],
        matrix[2][0],
        matrix[2][1],
        matrix[2][2]);
}

} // namespace bevel
