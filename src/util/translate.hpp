#pragma once

#include <string_view>

// TODO bevel namespace

class QColor;
class QString;
class QJsonValue;

extern QString translate(const std::string_view string);
extern QString translate(const QJsonValue& string);

extern QColor toColor(const QJsonValue& color);

extern QString retrieveStyleSheet(const QString& stylesheet);
extern QString retrieveStyleSheet(const QJsonValue& stylesheet);
