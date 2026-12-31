#pragma once

#include "core/handle.hpp"

#include <optional>

namespace bevel
{

class BObject;

class BClipboard
{
public:
    static void copyObject(const BEntityHandle<BObject>& handle);
    static std::optional<BEntityHandle<BObject>> pasteObject();
};

} // namespace bevel
