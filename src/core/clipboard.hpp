#pragma once

#include "core/gc/handle.hpp"

#include <optional>
#include <vector>

namespace bevel
{

class BObject;

class BClipboard
{
public:
    static void copyObjectList(const std::vector<BEntityHandleC<BObject>>& handles);
    static void copyObjectList(const std::vector<BEntityHandle<BObject>>& handles);
    static std::optional<std::vector<BEntityHandleC<BObject>>> pasteObjectList();
};

} // namespace bevel
