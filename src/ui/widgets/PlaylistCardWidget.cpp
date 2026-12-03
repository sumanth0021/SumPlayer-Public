#include "ui/widgets/PlaylistCardWidget.h"
#include "core/app/IconPath.h"
#include "ui/widgets/PlayerMenu.h"

#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <memory>

namespace SameknPlayer
{
    static const QString kMenuStyle =
    "QMenu {"
    "  background-color: rgba(30, 30, 30, 245);"
    "  border: 1px solid rgba(255, 255, 255, 25);"
    "  border-radius: 12px;"
    "  padding: 6px 4px;"
    "}"
    "QMenu::item {"
    "  padding: 8px 16px 8px 10px;"
    "  border-radius: 6px;"
    "  font-size: 13px;"
    "  color: rgba(255, 255, 255, 230);"
    "  min-width: 160px;"
    "  icon-size: 17px;"
    "}"
    "QMenu::item:selected {"
    "  background-color: rgba(255, 255, 255, 30);"
    "  color: #ffffff;"
    "}"
    "QMenu::item:disabled {"
    "  color: rgba(255, 255, 255, 70);"
    "}"
    "QMenu::separator {"
    "  height: 1px;"
    "  background: rgba(255, 255, 255, 22);"
    "  margin: 6px 10px;"
    "}"
    "QMenu::icon {"
    "  padding-left: 6px;"
    "  padding-right: 4px;"
    "}"
    "QMenu::indicator {"
    "  width: 16px;"
    "  height: 16px;"
    "  margin-left: 6px;"
    "}"
    "QMenu::right-arrow {"
    "  width: 9px;"
    "  height: 9px;"
    "}";

    PlaylistCardWidget::PlaylistCardWidget(const QString& name, int itemCount,
                        const QString& dateCreated,
                        const QString& thumbnailPath,
                        QWidget* parent)
        : QFrame(parent)
        , m_name(name)
        , m_metadata(QString("%1 %2 \u00b7 %3").arg(itemCount)
                         .arg(itemCount == 1 ? "video" : "videos").arg(dateCreated))
        , m_thumbnail(thumbnailPath)
    {
        setStyleSheet("PlaylistCardWidget { background: transparent; border: none; }");
        setCursor(Qt::PointingHandCursor);
        setFixedSize(294, 202);

        QToolButton* menuButton = new QToolButton(this);
        menuButton->setText(QStringLiteral("\u2022\u2022\u2022"));
        menuButton->setFixedSize(44, 30);
        menuButton->move((width() - menuButton->width()) / 2, 170);
        menuButton->setCursor(Qt::PointingHandCursor);
        menuButton->setStyleSheet(
            "QToolButton { color: #f2f2f2; font-size: 15px; letter-spacing: 2px; background: transparent; border: none; border-radius: 14px; }"
            "QToolButton:hover { background: rgba(255,255,255,20); }"
        );

        connect(menuButton, &QToolButton::clicked,
                this, &PlaylistCardWidget::showContextMenu);

    }

    void PlaylistCardWidget::paintEvent(QPaintEvent* event)
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        const QRectF cover(0, 0, 280, 160);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(255, 255, 255, 30));
        painter.drawRoundedRect(cover.translated(12, 4), 12, 12);
        painter.setBrush(QColor(255, 255, 255, 48));
        painter.drawRoundedRect(cover.translated(6, 2), 12, 12);
        QPainterPath clip;
        clip.addRoundedRect(cover, 12, 12);
        painter.save();
        painter.setClipPath(clip);
        painter.fillRect(cover, QColor("#191919"));
        if (!m_thumbnail.isNull())
        {
            const QPixmap image = m_thumbnail.scaled(cover.size().toSize(),
                Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
            const QPoint source((image.width() - int(cover.width())) / 2,
                                (image.height() - int(cover.height())) / 2);
            painter.drawPixmap(cover.toRect(), image, QRect(source, cover.size().toSize()));
        }
        else
        {
            const QPixmap icon = QIcon(iconPath("file-video-camera.svg")).pixmap(32, 32);
            painter.drawPixmap(QPoint((int(cover.width()) - icon.width()) / 2, 44), icon);
        }
        QLinearGradient shade(0, 70, 0, 160);
        shade.setColorAt(0, QColor(0, 0, 0, 0));
        shade.setColorAt(1, QColor(0, 0, 0, 205));
        painter.fillRect(cover, shade);
        painter.setPen(Qt::white);
        QFont titleFont = painter.font();
        titleFont.setPixelSize(15);
        titleFont.setWeight(QFont::DemiBold);
        painter.setFont(titleFont);
        painter.drawText(QRect(13, 109, 254, 23), Qt::AlignLeft | Qt::AlignVCenter,
            painter.fontMetrics().elidedText(m_name, Qt::ElideRight, 254));
        QFont metaFont = painter.font();
        metaFont.setPixelSize(11);
        metaFont.setWeight(QFont::Normal);
        painter.setFont(metaFont);
        painter.setPen(QColor(230, 230, 230));
        painter.drawText(QRect(13, 133, 254, 17), Qt::AlignLeft | Qt::AlignVCenter,
            painter.fontMetrics().elidedText(m_metadata, Qt::ElideRight, 254));
        painter.restore();
    }

    void PlaylistCardWidget::mousePressEvent(QMouseEvent* event)
    {
        if (event->button() == Qt::LeftButton && event->position().y() < 160)
            emit opened();
        QFrame::mousePressEvent(event);
    }

    void PlaylistCardWidget::showContextMenu()
    {
        std::unique_ptr<QMenu> menu(createPlaylistMenu(this));

        QAction* renameAction = menu->addAction(QIcon(iconPath("edit.svg")), "Rename");
        QAction* deleteAction = menu->addAction(QIcon(iconPath("trash.svg")), "Delete");

        QAction* chosen = nullptr;
        connect(menu.get(), &QMenu::triggered, menu.get(), [&chosen](QAction* action) { chosen = action; });
        positionPlaylistMenu(*menu, qobject_cast<QWidget*>(sender()));

        if (chosen == renameAction) emit renameRequested();
        else if (chosen == deleteAction) emit deleteRequested();
    }
}
