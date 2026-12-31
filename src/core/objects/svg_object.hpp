#pragma once

#include "core/objects/object.hpp"

#include "core/media/svg_media.hpp"

class QString;

namespace bevel
{

class BSvgMedia;

class BSvgObject
    : public BObject
{
public:
    using BObject::BObject;

    BObjectType type() const override;

    bool load(QString svgFile);

protected:
    BObjectHandle cloneImpl(BEntityPool<BObject>& pool) const override;
    void paintImpl(BRenderContext& ctx) const override;
    QString nameImpl() const override;

private:
    BSvgMedia m_media;
};

} // namespace bevel
