#include "core/clipboard.hpp"

#include "core/objects/object.hpp"

#include <generated/mime_type.hpp>

#include <QApplication>
#include <QClipboard>
#include <QIODevice>
#include <QMimeData>

namespace bevel
{

void BClipboard::copyObjectList(const std::vector<BObjectHandle>& handles)
{
    QByteArray bytes;
    QDataStream out(&bytes, QIODevice::WriteOnly);
    
    out << handles.size();
    for (BObjectHandleC handle : handles)
        out << handle;
    
    auto* mimeData = new QMimeData();
    mimeData->setData(mime::load(mime::application::object), bytes);
    QApplication::clipboard()->setMimeData(mimeData);
}

void BClipboard::copyObjectList(const std::vector<BObjectHandleC>& handles)
{
    QByteArray bytes;
    QDataStream out(&bytes, QIODevice::WriteOnly);

    out << handles.size();
    for (BObjectHandleC handle : handles)
        out << handle;

    auto* mimeData = new QMimeData();
    mimeData->setData(mime::load(mime::application::object), bytes);
    QApplication::clipboard()->setMimeData(mimeData);
}

std::optional<std::vector<BObjectHandleC>> BClipboard::pasteObjectList()
{
    const auto* mimeData = QApplication::clipboard()->mimeData();
    if (!mimeData || !mimeData->hasFormat(mime::load(mime::application::object)))
        return std::nullopt;

    QByteArray bytes = mimeData->data(mime::load(mime::application::object));
    QDataStream in(&bytes, QIODevice::ReadOnly);

    std::vector<BObjectHandleC> handles;
    size_t size;
    in >> size;
    handles.resize(size);
    for (BObjectHandleC& handle : handles)
        in >> handle;

    return handles;
}

} // namespace bevel
