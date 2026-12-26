#include "gui/viewport/camera.hpp"

#include <QTransform>

namespace bevel
{

void BCamera::startPanning(BVec2 at)
{
    m_panning = true;
    m_lastMousePosition = at;
}

bool BCamera::stopPanning()
{
    if (m_panning)
    {
        m_panning = false;
        return true;
    }
    else
        return false;
}

bool BCamera::moveMouse(BVec2 to)
{
    if (!m_panning)
        return false;

    const BVec2 delta = to - m_lastMousePosition;
    m_transform.translation.x() += delta.x();
    m_transform.translation.y() += delta.y();
    m_lastMousePosition = to;

    return true;
}

bool BCamera::zoom(BVec2 at, float by, BIVec2 viewportSize)
{
    if (by == 0.f)
        return false;

    const float factor = std::pow(1.15f, by / 120.f);
    const float oldZoom = m_transform.scale.x();
    const float newZoom = std::clamp(oldZoom * factor, 0.01f, 100.f);

    if (newZoom == oldZoom)
        return false;

    const BVec2 cursor = at - 0.5f * viewportSize;

    const BVec2 worldPosition(
        (cursor.x() - m_transform.translation.x()) / oldZoom,
        (cursor.y() - m_transform.translation.y()) / oldZoom
    );

    m_transform.scale = { newZoom, newZoom };
    m_transform.translation = {
        cursor.x() - worldPosition.x() * newZoom,
        cursor.y() - worldPosition.y() * newZoom
    };

    return true;
}

QTransform BCamera::convertTransform() const
{
    return m_transform.convertMatrix();
}

} // namespace bevel
