#pragma once

#include <string_view>

class QColor;
class QIcon;
class QJsonValue;
class QString;

namespace bevel
{

extern QString translate(const std::string_view string);
extern QString translate(const QJsonValue& string);

extern QColor toColor(const QJsonValue& color);

extern QString retrieveStyleSheet(const QString& stylesheet);
extern QString retrieveStyleSheet(const QJsonValue& stylesheet);

extern QIcon toIcon(const QJsonValue& icon);

} // namespace bevel
