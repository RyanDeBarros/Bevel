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
    static void copyObjectList(const std::vector<BEntityHandle<BObject>>& handles);
    static std::optional<std::vector<BEntityHandle<BObject>>> pasteObjectList();
};

} // namespace bevel
