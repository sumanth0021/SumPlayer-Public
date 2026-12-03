#include "ui/widgets/PlaylistItemWidget.h"
#include "core/app/IconPath.h"
#include "ui/widgets/PlayerMenu.h"

#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QMouseEvent>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <memory>

namespace SameknPlayer{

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

    PlaylistItemWidget::PlaylistItemWidget(const QString& displayName,
                                        const QString& thumbnailPath,
                                        QWidget* parent)
        : QFrame(parent)
        , m_displayName(displayName)
        , m_thumbnail(thumbnailPath)
    

    {
        setStyleSheet("PlaylistItemWidget { background: transparent; border: none; }");
        setCursor(Qt::PointingHandCursor);
        setFixedSize(360, 236);

        QToolButton* menuButton = new QToolButton(this);
        menuButton->setText(QStringLiteral("\u2022\u2022\u2022"));
        menuButton->setFixedSize(44, 30);
        menuButton->move((width() - menuButton->width()) / 2, 204);
        menuButton->setCursor(Qt::PointingHandCursor);
        menuButton->setStyleSheet(
            "QToolButton { color: #f2f2f2; font-size: 15px; letter-spacing: 2px; background: transparent; border: none; border-radius: 14px; }"
            "QToolButton:hover { background: rgba(255,255,255,20); }"
        );

        connect(menuButton , &QToolButton::clicked, this , &PlaylistItemWidget::showContextMenu);

    }

    void PlaylistItemWidget::paintEvent(QPaintEvent* event)
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        const QRect cover(0, 0, width(), 202);
        QPainterPath clip;
        clip.addRoundedRect(QRectF(cover), 18, 18);
        painter.save();
        painter.setClipPath(clip);
        painter.fillRect(cover, QColor("#191919"));
        if (!m_thumbnail.isNull())
        {
            const QPixmap image = m_thumbnail.scaled(cover.size(),
                Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
            const QPoint source((image.width() - cover.width()) / 2,
                                (image.height() - cover.height()) / 2);
            painter.drawPixmap(cover, image, QRect(source, cover.size()));
        }
        else
        {
            const QPixmap icon = QIcon(iconPath("file-video-camera.svg")).pixmap(40, 40);
            painter.drawPixmap(QPoint((cover.width() - icon.width()) / 2, 65), icon);
        }
        QLinearGradient shade(0, 100, 0, cover.height());
        shade.setColorAt(0, QColor(0, 0, 0, 0));
        shade.setColorAt(1, QColor(0, 0, 0, 205));
        painter.fillRect(cover, shade);
        QFont titleFont = painter.font();
        titleFont.setPixelSize(20);
        titleFont.setWeight(QFont::DemiBold);
        painter.setFont(titleFont);
        painter.setPen(Qt::white);
        painter.drawText(QRect(14, 158, cover.width() - 28, 30),
            Qt::AlignLeft | Qt::AlignVCenter,
            painter.fontMetrics().elidedText(m_displayName, Qt::ElideRight, cover.width() - 28));
        painter.restore();
    }

    void PlaylistItemWidget::showContextMenu()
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

    void PlaylistItemWidget::mouseReleaseEvent(QMouseEvent* event)
    {
        if (event->button() == Qt::LeftButton &&
            QRect(0, 0, width(), 202).contains(event->position().toPoint()))
        {
            emit playRequested();
            event->accept();
            return;
        }
        QFrame::mouseReleaseEvent(event);
    }
}
