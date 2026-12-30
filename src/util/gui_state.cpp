#include "util/gui_state.hpp"

#include <QStandardPaths>

namespace bevel
{

BGuiState::BGuiState()
    : QSettings(
        QStandardPaths::writableLocation(QStandardPaths::StateLocation) + "/gui_state.ini",
        QSettings::IniFormat)
{
}

} // namespace bevel
