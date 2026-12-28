#include "util/notifier.hpp"

#include <QMessageBox>

namespace bevel
{

void postNotification(BLogLevel level, const QString& title, const QString& description)
{
    switch (level)
    {
    case BLogLevel::Trace:
    case BLogLevel::Debug:
    case BLogLevel::Info:
        QMessageBox::information(nullptr, title, description);
        break;

    case BLogLevel::Warning:
        QMessageBox::warning(nullptr, title, description);
        break;

    case BLogLevel::Error:
    case BLogLevel::Critical:
    case BLogLevel::Fatal:
        QMessageBox::critical(nullptr, title, description);
        break;
    }

    // TODO log as well
}

} // namespace bevel
