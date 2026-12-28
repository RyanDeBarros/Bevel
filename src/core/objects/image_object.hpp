#pragma once

#include "core/objects/object.hpp"

#include "core/media/media_instance.hpp"

namespace bevel
{

class BImageMedia;

class BImageObject
    : public BObject
{
public:
    BImageObject();

    void paint(BRenderContext& ctx) override;

    bool load(const QString& imageFile);

protected:
    QString nameImpl() const override;

private:
    const BImageMedia& image() const;
    BImageMedia& image();

private:
    BMediaInstance m_media;
};

} // namespace bevel
