#pragma once

#include "core/media/media.hpp"

#include <QSvgRenderer>

namespace bevel
{

class BSvgMedia
    : public BMedia
{
public:
    void paint(BRenderContext& ctx) const override;

    bool load(const QString& file);
    QString filename() const;

private:
    mutable QSvgRenderer m_graphic;
    QString m_filename;
};

} // namespace bevel
