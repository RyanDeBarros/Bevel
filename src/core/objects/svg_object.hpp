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
    BObjectHandle cloneImpl(BEntityPool<BObject>& pool) const;
    void paintImpl(BRenderContext& ctx) override;
    QString nameImpl() const override;

private:
    BSvgMedia m_media;
};

} // namespace bevel
