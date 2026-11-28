#include "ui/widgets/PlaylistCardWidget.h"
#include "core/app/IconPath.h"
<<<<<<< HEAD
=======
#include "ui/widgets/PlayerMenu.h"
>>>>>>> private/main

#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QPixmap>
<<<<<<< HEAD
=======
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <memory>
>>>>>>> private/main

namespace SumPlayer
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
<<<<<<< HEAD
    {
        setStyleSheet(
            "QFrame {"
            "  background-color: #161616;"
            "  border: 1px solid #2a2a2a;"
            "  border-radius: 10px;"
            "}"
            "QFrame:hover {"
            "  background-color: #1c1c1c;"
            "  border: 1px solid #3a3a3a;"
            "}"
        );
        setCursor(Qt::PointingHandCursor);
        setFixedSize(280, 200);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);

        QLabel* thumb = new QLabel(this);
        thumb->setFixedHeight(140);
        thumb->setAlignment(Qt::AlignCenter);
        thumb->setStyleSheet(
            "background-color: #0e0e0e;"
            "border: none;"
            "border-top-left-radius: 10px;"
            "border-top-right-radius: 10px;"
        );

        QPixmap pixmap(thumbnailPath);
        if (!thumbnailPath.isEmpty() && !pixmap.isNull())
        {
            thumb->setPixmap(pixmap.scaled(280, 140, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
            thumb->setScaledContents(false);
        }
        else
        {
            thumb->setPixmap(QIcon(iconPath("file-video-camera.svg")).pixmap(32, 32));
        }

        QWidget* infoBar = new QWidget(this);
        infoBar->setStyleSheet("background: transparent; border: none;");
        QHBoxLayout* infoLayout = new QHBoxLayout(infoBar);
        infoLayout->setContentsMargins(14, 10, 8, 10);

        QVBoxLayout* textLayout = new QVBoxLayout();
        textLayout->setSpacing(2);
        QLabel* nameLabel = new QLabel(name, this);
        nameLabel->setStyleSheet(
            "color: #ffffff; font-size: 14px; font-weight: 600; border: none; background: transparent;"
        );
        QLabel* metaLabel = new QLabel(
            QString("%1 videos \u00B7 %2").arg(itemCount).arg(dateCreated), this);
        metaLabel->setStyleSheet(
            "color: #888888; font-size: 11px; border: none; background: transparent;"
        );

        textLayout->addWidget(nameLabel);
        textLayout->addWidget(metaLabel);

        QToolButton* menuButton = new QToolButton(this);
        menuButton->setIcon(QIcon(iconPath("more-vertical.svg")));
        menuButton->setIconSize(QSize(16, 16));
        menuButton->setFixedSize(28, 28);
        menuButton->setStyleSheet(
            "QToolButton { background: transparent; border: none; border-radius: 14px; }"
=======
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
>>>>>>> private/main
            "QToolButton:hover { background: rgba(255,255,255,20); }"
        );

        connect(menuButton, &QToolButton::clicked,
                this, &PlaylistCardWidget::showContextMenu);

<<<<<<< HEAD
        infoLayout->addLayout(textLayout);
        infoLayout->addStretch();
        infoLayout->addWidget(menuButton);

        layout->addWidget(thumb);
        layout->addWidget(infoBar);
=======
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
>>>>>>> private/main
    }

    void PlaylistCardWidget::mousePressEvent(QMouseEvent* event)
    {
<<<<<<< HEAD
        emit opened();
=======
        if (event->button() == Qt::LeftButton && event->position().y() < 160)
            emit opened();
>>>>>>> private/main
        QFrame::mousePressEvent(event);
    }

    void PlaylistCardWidget::showContextMenu()
    {
<<<<<<< HEAD
        QMenu menu(this);
        menu.setStyleSheet(kMenuStyle);

        QAction* renameAction = menu.addAction(QIcon(iconPath("edit.svg")), "Rename");
        QAction* deleteAction = menu.addAction(QIcon(iconPath("trash.svg")), "Delete");

        QAction* chosen = menu.exec(QCursor::pos());
=======
        std::unique_ptr<QMenu> menu(createPlaylistMenu(this));

        QAction* renameAction = menu->addAction(QIcon(iconPath("edit.svg")), "Rename");
        QAction* deleteAction = menu->addAction(QIcon(iconPath("trash.svg")), "Delete");

        QAction* chosen = nullptr;
        connect(menu.get(), &QMenu::triggered, menu.get(), [&chosen](QAction* action) { chosen = action; });
        positionPlaylistMenu(*menu, qobject_cast<QWidget*>(sender()));
>>>>>>> private/main

        if (chosen == renameAction) emit renameRequested();
        else if (chosen == deleteAction) emit deleteRequested();
    }
<<<<<<< HEAD
}
=======
}
>>>>>>> private/main
