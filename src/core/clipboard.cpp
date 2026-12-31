#include "core/clipboard.hpp"

#include "core/objects/object.hpp"

#include <generated/mime_type.hpp>

#include <QApplication>
#include <QClipboard>
#include <QIODevice>
#include <QMimeData>

namespace bevel
{

void BClipboard::copyObject(const BEntityHandle<BObject>& handle)
{
    QByteArray bytes;
    QDataStream out(&bytes, QIODevice::WriteOnly);
    out << handle;
    auto* mimeData = new QMimeData();
    mimeData->setData(mime::load(mime::application::object), bytes);
    QApplication::clipboard()->setMimeData(mimeData);
}

std::optional<BObjectHandle> BClipboard::pasteObject()
{
    const auto* mimeData = QApplication::clipboard()->mimeData();
    if (!mimeData || !mimeData->hasFormat(mime::load(mime::application::object)))
        return std::nullopt;

    QByteArray bytes = mimeData->data(mime::load(mime::application::object));
    QDataStream in(&bytes, QIODevice::ReadOnly);
    BObjectHandle handle;
    in >> handle;
    return handle;
}

} // namespace bevel
