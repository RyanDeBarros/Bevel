#pragma once

#include <string_view>

class QString;
class QJsonValue;

extern QString translate(const std::string_view string);
extern QString translate(const QJsonValue& string);
