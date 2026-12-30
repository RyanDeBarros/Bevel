#pragma once

#include <QSettings>

namespace bevel
{

struct BGuiState
    : public QSettings
{
    BGuiState();
};

} // namespace bevel
