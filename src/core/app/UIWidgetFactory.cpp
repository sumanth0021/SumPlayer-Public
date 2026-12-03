#include "core/app/UIWidgetFactory.h"
#include "core/app/IconPath.h"
#include "ui/widgets/ClickableSlider.h"

#include <QPushButton>
#include <QColor>
#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QBoxLayout>
#include <QStyleFactory>
#include <QJsonArray>
#include <QIcon>
#include <QPixmap>

namespace SameknPlayer
{
    QWidget* UIWidgetFactory::build(const QJsonObject& node, QWidget* parent, QMap<QString, QWidget*>& roleMap)
    {
        QString type = node.value("type").toString("container");
        QWidget* widget = nullptr;

        if (type == "container")     widget = buildContainer(node, parent, roleMap);
        else if (type == "button")   widget = buildButton(node, parent);
        else if (type == "label")    widget = buildLabel(node, parent);
        else if (type == "image")    widget = buildLabel(node, parent); // icon-only label
        else if (type == "slider")   widget = buildSlider(node, parent);
        else                         widget = buildContainer(node, parent, roleMap); // unknown type -> inert empty box, never crashes

        if (widget)
        {
            QString role = node.value("role").toString();
            if (!role.isEmpty())
                roleMap.insert(role, widget);
        }

        return widget;
    }

    QWidget* UIWidgetFactory::buildContainer(const QJsonObject& node, QWidget* parent, QMap<QString, QWidget*>& roleMap)
    {
        QWidget* container = new QWidget(parent);
        container->setAttribute(Qt::WA_StyledBackground, true); // required for QWidget to honor background-color in stylesheets

        QString direction = node.value("direction").toString("row");
        QBoxLayout* layout = (direction == "column")
            ? static_cast<QBoxLayout*>(new QVBoxLayout(container))
            : static_cast<QBoxLayout*>(new QHBoxLayout(container));

        layout->setSpacing(node.value("spacing").toInt(0));

        QJsonObject margins = node.value("margins").toObject();
        layout->setContentsMargins(
            margins.value("left").toInt(0),
            margins.value("top").toInt(0),
            margins.value("right").toInt(0),
            margins.value("bottom").toInt(0)
        );

        QJsonObject style = node.value("style").toObject();
        container->setStyleSheet(styleObjectToStyleSheet(style, "QWidget"));

        for (const QJsonValue& childVal : node.value("children").toArray())
        {
            QJsonObject childNode = childVal.toObject();
            QString childType = childNode.value("type").toString();

            if (childType == "spacer")
            {
                QString mode = childNode.value("mode").toString("stretch");
                if (mode == "stretch")
                    layout->addStretch();
                else
                    layout->addSpacing(childNode.value("size").toInt(10));
                continue;
            }

            QWidget* child = build(childNode, container, roleMap);
            if (child) layout->addWidget(child);
        }

        return container;
    }

    QWidget* UIWidgetFactory::buildButton(const QJsonObject& node, QWidget* parent)
    {
        QPushButton* btn = new QPushButton(parent);

        int size = node.value("size").toInt(36);
        btn->setFixedSize(size, size);

        QString iconName = node.value("icon").toString();
        if (!iconName.isEmpty())
        {
            btn->setIcon(QIcon(iconPath(iconName)));
            int iconSize = qMax(10, (int)(size * 0.5));
            btn->setIconSize(QSize(iconSize, iconSize));
        }

        QString text = node.value("text").toString();
        if (!text.isEmpty()) btn->setText(text);

        btn->setCheckable(node.value("checkable").toBool(false));

        QJsonObject style = node.value("style").toObject();
        QString css = styleObjectToStyleSheet(style, "QPushButton");

        if (!style.contains("hoverBackground"))
            css += "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }";
        else
            css += QString("QPushButton:hover { background: %1; border-radius: 18px; }")
                       .arg(style.value("hoverBackground").toString());

        if (btn->isCheckable())
            css += "QPushButton:checked { background: rgba(255,255,255,40); border-radius: 18px; }";

        btn->setStyleSheet(css);
        return btn;
    }

    QWidget* UIWidgetFactory::buildLabel(const QJsonObject& node, QWidget* parent)
    {
        QLabel* label = new QLabel(parent);

        QString text = node.value("text").toString();
        if (!text.isEmpty()) label->setText(text);

        QString iconName = node.value("icon").toString();
        if (!iconName.isEmpty())
        {
            int size = node.value("size").toInt(24);
            label->setPixmap(QIcon(iconPath(iconName)).pixmap(size, size));
        }

        QJsonObject style = node.value("style").toObject();
        label->setStyleSheet(styleObjectToStyleSheet(style, "QLabel"));
        return label;
    }

    QWidget* UIWidgetFactory::buildSlider(const QJsonObject& node, QWidget* parent)
    {
        // progressSlider role always gets click-to-seek behavior, regardless
        // of a "clickable" override — this role has to support seeking to
        // actually function, so it isn't left as a silent footgun.
        bool isProgressRole = (node.value("role").toString() == "progressSlider");
        bool isVolumeRole = (node.value("role").toString() == "volumeSlider");
        bool clickable = isProgressRole || isVolumeRole || node.value("clickable").toBool(false);

        QSlider* slider = clickable
            ? static_cast<QSlider*>(new ClickableSlider(Qt::Horizontal, parent))
            : new QSlider(Qt::Horizontal, parent);

        slider->setStyle(QStyleFactory::create("Fusion"));
        slider->setRange(0, node.value("max").toInt(1000));
        slider->setValue(0);

        int width = node.value("width").toInt(0);
        if (width > 0) slider->setFixedWidth(width);

        QJsonObject style = node.value("style").toObject();
        int height       = style.value("height").toInt(4);
        int radius       = style.value("borderRadius").toInt(2);
        QString color    = style.value("color").toString("#e6e6e6");
        QString track    = style.value("trackColor").toString("rgba(255,255,255,0.51)");
        int handleSize   = height + 6;

        if (auto* progress = qobject_cast<ClickableSlider*>(slider);
            progress && (isProgressRole || isVolumeRole))
        {
            const QString thumbColor = style.value("thumbColor").toString("#ffffff");
            const int hoverHeight = style.value("hoverHeight").toInt(height + 2);
            const int thumbSize = style.value("thumbSize").toInt(height + 6);
            const bool thumbOnHover = style.value("thumbVisibility").toString("hover") == "hover";
            // Keep the unplayed section video-transparent across every
            // player theme instead of inheriting a dark theme track color.
            const int trackAlpha = 18;
            progress->setProgressAppearance(QColor(255, 255, 255, trackAlpha), QColor(color),
                QColor(thumbColor), height, hoverHeight, thumbSize, thumbOnHover);
            progress->setMinimumHeight(qMax(22, thumbSize + 8));
            return slider;
        }

        QString css = QString(
            "QSlider { background: transparent; }"
            "QSlider::groove:horizontal { height: %1px; background: %2; border: none; border-radius: %3px; }"
            "QSlider::handle:horizontal { width: %4px; height: %4px; margin: -%5px 0; background: %6; border: none; border-radius: %7px; }"
            "QSlider::sub-page:horizontal { background: %6; border: none; border-radius: %3px; }"
            "QSlider::add-page:horizontal { background: %2; border: none; border-radius: %3px; }"
        ).arg(height).arg(track).arg(radius).arg(handleSize).arg(handleSize / 2).arg(color).arg(handleSize / 2);

        slider->setStyleSheet(css);
        return slider;
    }

    QString UIWidgetFactory::styleObjectToStyleSheet(const QJsonObject& style, const QString& widgetClass)
    {
        QStringList props;
        if (style.contains("background"))   props << QString("background: %1;").arg(style["background"].toString());
        if (style.contains("color"))        props << QString("color: %1;").arg(style["color"].toString());
        if (style.contains("fontFamily"))   props << QString("font-family: '%1';").arg(style["fontFamily"].toString());
        if (style.contains("fontSize"))     props << QString("font-size: %1px;").arg(style["fontSize"].toInt());
        if (style.contains("fontWeight"))   props << QString("font-weight: %1;").arg(style["fontWeight"].toString());
        if (style.contains("padding"))      props << QString("padding: %1;").arg(style["padding"].toString());
        if (style.contains("borderRadius")) props << QString("border-radius: %1px;").arg(style["borderRadius"].toInt());
        if (style.contains("border"))       props << QString("border: %1;").arg(style["border"].toString());

        if (props.isEmpty())
            props << "background: transparent; border: none;";

        return QString("%1 { %2 }").arg(widgetClass, props.join(" "));
    }
}
