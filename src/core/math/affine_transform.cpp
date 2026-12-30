#include "core/math/affine_transform.hpp"

#include <QTransform>

namespace bevel
{

BMat3x3 BAffineTransform::matrix() const
{
    return translationMatrix3x3(translation) * rotationMatrix3x3(rotation) * scaleMatrix3x3(scale);
}

QTransform BAffineTransform::convertMatrix() const
{
    return convertTransform(matrix());
}

} // namespace bevel
