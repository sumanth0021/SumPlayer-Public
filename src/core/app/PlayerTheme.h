#pragma once
#include <QString>
#include <QJsonObject>

namespace SameknPlayer
{
    // A theme is now just an id/name plus a raw JSON UI tree. No fixed
    // layout enum, no fixed style fields — everything lives in rootNode.
    struct PlayerTheme
    {
        QString id;
        QString displayName;
        QString backgroundColor = "#000000";
        QString overlayColor = "rgba(0, 0, 0, 190)";
        QString primaryColor = "#e6e6e6";
        QString secondaryColor = "#cccccc";
        QString accentColor = "#ff375f";
        QString sliderTrackColor = "rgba(255, 255, 255, 0.51)";
        QString fontFamily;
        int borderRadius = 18;
        enum class ControlLayout { Standard, Centered, Compact, Stacked };
        ControlLayout controlLayout = ControlLayout::Standard;
        QString iconSetFolder;
        QJsonObject rootNode;
    };
}
