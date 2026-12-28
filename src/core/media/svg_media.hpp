#pragma once

#include "core/media/media.hpp"

#include <QSvgRenderer>

namespace bevel
{

class BSvgMedia
    : public BMedia
{
public:
    void paint(BRenderContext& ctx) override;

    bool load(const QString& file);

private:
    QSvgRenderer m_graphic;
};

} // namespace bevel
