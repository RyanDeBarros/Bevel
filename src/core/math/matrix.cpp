#include <core/math/matrix.hpp>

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

} // namespace bevel
