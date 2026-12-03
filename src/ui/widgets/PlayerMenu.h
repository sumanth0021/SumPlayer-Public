#pragma once

#include <QString>

class QMenu;
class QWidget;

namespace SameknPlayer
{
// Creates a menu with the same appearance as the player controls.
QMenu* createPlayerMenu(QWidget* parent, const QString& heading = {});
QMenu* createPlaylistMenu(QWidget* parent);
void positionPlaylistMenu(QMenu& menu, QWidget* anchor);
}
