#include "core/math/vector.hpp"

#include <QPoint>
#include <QSize>

namespace bevel
{

QPointF convertPoint(BVec2 pt)
{
    return { pt.x(), pt.y() };
}

BVec2 convertPoint(QPointF pt)
{
    return {
        static_cast<float>(pt.x()),
        static_cast<float>(pt.y())
    };
}

QPoint convertPoint(BIVec2 pt)
{
    return { pt.x(), pt.y() };
}

BIVec2 convertPoint(QPoint pt)
{
    return { pt.x(), pt.y() };
}

QSizeF convertSize(BVec2 size)
{
    return { size.x(), size.y() };
}

BVec2 convertSize(QSizeF size)
{
    return {
        static_cast<float>(size.width()),
        static_cast<float>(size.height())
    };
}

QSize convertSize(BIVec2 size)
{
    return { size.x(), size.y() };
}

BIVec2 convertSize(QSize size)
{
    return { size.width(), size.height() };
}

} // namespace bevel
