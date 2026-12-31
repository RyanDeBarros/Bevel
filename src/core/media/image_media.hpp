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
    void paint(BRenderContext& ctx) const override;

    bool load(const QString& file);
    QString filename() const;

private:
    QImage m_image;
    BVec2 m_pivot = { 0.5f, 0.5f };
    QString m_filename;
};

} // namespace bevel
