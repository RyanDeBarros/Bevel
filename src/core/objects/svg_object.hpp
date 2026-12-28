#pragma once

#include "core/objects/object.hpp"

#include "core/media/media_instance.hpp"

class QString;

namespace bevel
{

class BSvgMedia;

class BSvgObject
    : public BObject
{
public:
    BSvgObject();

    void paint(BRenderContext& ctx) override;

    bool load(QString svgFile);

protected:
    QString nameImpl() const override;

private:
    const BSvgMedia& svg() const;
    BSvgMedia& svg();

private:
    BMediaInstance m_media;
};

} // namespace bevel
