#include "core/media/media_instance.hpp"

#include "core/media/media.hpp"

#include "core/render_context.hpp"

namespace bevel
{

void BMediaInstance::paint(BRenderContext& ctx)
{
    auto _ = BRenderTransaction(ctx);

    // TODO sort by z-index

    ctx.applyTransform(transform);

    if (media)
        media->paint(ctx);

    for (auto& child : children)
        child.paint(ctx);
}

} // namespace bevel
