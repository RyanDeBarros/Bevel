#pragma once

#include "core/objects/object.hpp"

#include "core/media/media_instance.hpp"

class QString;

namespace bevel
{

class BImageMedia;

class BImageObject
    : public BObject
{
public:
    BImageObject();

    void load(const QString& imageFile);

    void paint(BRenderContext& ctx) override;

private:
    const BImageMedia& image() const;
    BImageMedia& image();

private:
    BMediaInstance m_media;
};

} // namespace bevel
