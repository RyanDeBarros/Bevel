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
    QString filename() const;

private:
    QSvgRenderer m_graphic;
    QString m_filename;
};

} // namespace bevel
