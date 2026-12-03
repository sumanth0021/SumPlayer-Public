#pragma once
#include <QWidget>
#include <QMap>
#include <QJsonObject>
#include <QString>

namespace SameknPlayer
{
    // Builds an arbitrary widget tree from a JSON spec. Any node with a
    // "role" field gets registered in roleMap so MainWindow can find it
    // afterward and wire it to real logic (or just read its live pointer
    // for updates). Nodes without a recognized role render but do nothing.
    class UIWidgetFactory
    {
    public:
        static QWidget* build(const QJsonObject& node, QWidget* parent, QMap<QString, QWidget*>& roleMap);

    private:
        static QWidget* buildContainer(const QJsonObject& node, QWidget* parent, QMap<QString, QWidget*>& roleMap);
        static QWidget* buildButton(const QJsonObject& node, QWidget* parent);
        static QWidget* buildLabel(const QJsonObject& node, QWidget* parent);
        static QWidget* buildSlider(const QJsonObject& node, QWidget* parent);
        static QString  styleObjectToStyleSheet(const QJsonObject& style, const QString& widgetClass);
    };
}