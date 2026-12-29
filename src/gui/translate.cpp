#include "gui/translate.hpp"

#include <QColor>
#include <QCoreApplication>
#include <QFile>
#include <QIcon>
#include <QJsonValue>

#include <generated/color_decl.hpp>

namespace bevel
{

QString translate(const std::string_view string)
{
    return QCoreApplication::translate("util", string.data());
}

QString translate(const QJsonValue& string)
{
    return translate(string.toString().toStdString());
}

QColor toColor(const QJsonValue& color)
{
    return QColor(color.toString());
}

QString retrieveStyleSheet(const QString& stylesheet)
{
    const QString qrc_path = QStringLiteral(":/sheets/") + stylesheet;

    QFile file(qrc_path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        throw std::runtime_error("Cannot open \"" + qrc_path.toStdString() + "\" for reading");
    }

    QString content = file.readAll();

    QRegularExpression regex(R"(\{\{(.*?)\}\})");

    QRegularExpressionMatchIterator matches = regex.globalMatch(content);

    while (matches.hasNext())
    {
        QRegularExpressionMatch match = matches.next();

        QString variable = match.captured(1);
        QString replacement = dark::load(variable).name();

        content.replace(match.captured(0), replacement);
    }

    return content;
}

QString retrieveStyleSheet(const QJsonValue& stylesheet)
{
    return retrieveStyleSheet(stylesheet.toString());
}

QIcon toIcon(const QJsonValue& icon)
{
    return QIcon(icon.toString());
}

} // namespace bevel
