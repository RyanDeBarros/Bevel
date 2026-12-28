#pragma once

#include "util/log_level.hpp"

class QString;

namespace bevel
{

extern void postNotification(BLogLevel level, const QString& title, const QString& description);

} // namespace bevel
