#pragma once

#include "core/objects/object.hpp"

#include "core/media/image_media.hpp"

namespace bevel
{

class BImageMedia;

class BImageObject
    : public BObject
{
public:
    using BObject::BObject;

    BObjectType type() const override;

    bool load(const QString& imageFile);

protected:
    void paintImpl(BRenderContext& ctx) override;
    QString nameImpl() const override;

private:
    BImageMedia m_media;
};

} // namespace bevel
