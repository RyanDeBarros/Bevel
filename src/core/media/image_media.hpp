#pragma once

#include "core/media/media.hpp"

#include "core/math/vector.hpp"

#include <QImage>

namespace bevel
{

class BImageMedia
    : public BMedia
{
public:
    void paint(BRenderContext& ctx) override;

    bool load(const QString& file);

private:
    QImage m_image;
    BVec2 m_pivot = { 0.5f, 0.5f };
};

} // namespace bevel
