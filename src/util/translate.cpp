#include <util/translate.hpp>

#include <QCoreApplication>
#include <QJsonValue>

QString translate(const std::string_view string)
{
    return QCoreApplication::translate("util", string.data());
}

QString translate(const QJsonValue& string)
{
    return translate(string.toString().toStdString());
}
