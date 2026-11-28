#include "ui/windows/MainWindow.h"

#include "core/app/AppSettings.h"
#include "core/app/IconPath.h"
<<<<<<< HEAD
=======
#include "core/app/PlayerTheme.h"
#include "core/app/ThemeManager.h"
#include "core/app/UIWidgetFactory.h"
>>>>>>> private/main
#include "core/audio/AudioOutput.h"
#include "core/media/MediaProbe.h"
#include "core/playback/PlaybackEngine.h"
#include "core/playlist/PlaylistManager.h"
#include "core/playlist/PlaylistStore.h"
#include "ui/screens/HomeScreen.h"
#include "ui/screens/PlaylistDetailScreen.h"
#include "ui/screens/SettingsScreen.h"
<<<<<<< HEAD
#include "ui/widgets/ClickableSlider.h"
#include "ui/widgets/VideoWidget.h"

#include <QAction>
#include <QFileDialog>
#include <QFileInfo>
=======
#include "ui/MediaFileDialogFilter.h"
#include "ui/widgets/ClickableSlider.h"
#include "ui/widgets/PlayerMenu.h"
#include "ui/widgets/VideoWidget.h"

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QDateTime>
#include <QEasingCurve>
#include <QFileDialog>
#include <QFileInfo>
#include <QGraphicsOpacityEffect>
>>>>>>> private/main
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
<<<<<<< HEAD
#include <QPushButton>
#include <QRect>
#include <QScreen>
#include <QSlider>
#include <QStackedLayout>
#include <QStackedWidget>
#include <QStyleFactory>
#include <QString>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <chrono>
#include <iostream>
=======
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QPointer>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QRect>
#include <QScreen>
#include <QSlider>
#include <QShowEvent>
#include <QSequentialAnimationGroup>
#include <QStackedLayout>
#include <QStackedWidget>
#include <QStyleFactory>
#include <QStyleOptionMenuItem>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QVariantAnimation>
#include <QVBoxLayout>
#include <QWidget>
#include <QWidgetAction>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

#include <chrono>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <utility>
>>>>>>> private/main

namespace SumPlayer
{

<<<<<<< HEAD
=======
class GlassMenu final : public QMenu
{
public:
    explicit GlassMenu(QWidget* parent = nullptr)
        : QMenu(parent)
    {
        // A QMenu is its own top-level popup. It must have a transparent
        // backing surface before Qt can composite the palette's alpha value
        // over the video instead of blending it into a dark native fallback.
        setWindowFlags(Qt::Popup | Qt::FramelessWindowHint |
                       Qt::NoDropShadowWindowHint);
        setAttribute(Qt::WA_TranslucentBackground, true);
        setAttribute(Qt::WA_NoSystemBackground, true);
        setAutoFillBackground(false);

        m_hoverAnimation = new QVariantAnimation(this);
        m_hoverAnimation->setDuration(150);
        m_hoverAnimation->setEasingCurve(QEasingCurve::OutCubic);
        connect(m_hoverAnimation, &QVariantAnimation::valueChanged, this,
                [this](const QVariant& value) { m_hoverOpacity = value.toReal(); update(); });
        connect(this, &QMenu::hovered, this, [this](QAction* action)
        {
            if (m_hoverAction == action) return;
            m_hoverAction = action;
            m_hoverAnimation->stop();
            m_hoverAnimation->setStartValue(0.0);
            m_hoverAnimation->setEndValue(1.0);
            m_hoverAnimation->start();
        });
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QMenu::showEvent(event);
#ifdef Q_OS_WIN
        // Request blur only inside the rounded popup. Windows may ignore this
        // legacy DWM effect on systems where blur-behind is unavailable.
        const HWND handle = reinterpret_cast<HWND>(winId());
        RECT bounds{};
        if (handle && GetClientRect(handle, &bounds))
        {
            const int diameter = qRound(48 * devicePixelRatioF());
            HRGN region = CreateRoundRectRgn(0, 0, bounds.right, bounds.bottom,
                                            diameter, diameter);
            if (region)
            {
                DWM_BLURBEHIND blur{};
                blur.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
                blur.fEnable = TRUE;
                blur.hRgnBlur = region;
                DwmEnableBlurBehindWindow(handle, &blur);
                DeleteObject(region);
            }
        }
#endif
    }

    void leaveEvent(QEvent* event) override
    {
        QMenu::leaveEvent(event);
        m_hoverAction = nullptr;
        m_hoverAnimation->stop();
        m_hoverOpacity = 0.0;
        update();
    }

    void paintEvent(QPaintEvent* event) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setCompositionMode(QPainter::CompositionMode_Source);
        painter.fillRect(rect(), Qt::transparent);
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        const QRectF panel = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        QPainterPath panelPath;
        panelPath.addRoundedRect(panel, 12, 12);
        painter.setPen(QPen(QColor("#34343b"), 1));
        painter.setBrush(QColor("#1c1c20"));
        painter.drawPath(panelPath);
        // Draw the actions without asking QMenu to repaint its native panel.
        // A native rectangular panel/backdrop can fill the transparent corners
        // even when the visible glass surface is rounded.
        painter.setClipRegion(event->region());
        for (QAction* action : actions())
        {
            if (!action->isVisible() || qobject_cast<QWidgetAction*>(action))
                continue;
            QStyleOptionMenuItem option;
            initStyleOption(&option, action);
            option.rect = actionGeometry(action);
            style()->drawControl(QStyle::CE_MenuItem, &option, &painter, this);
        }
    }

private:
    QPointer<QAction> m_hoverAction;
    QVariantAnimation* m_hoverAnimation = nullptr;
    qreal m_hoverOpacity = 0.0;
};

#ifdef Q_OS_WIN
static void applyBlackNativeCaptionBar(QWidget* window)
{
    if (!window) return;

    const HWND handle = reinterpret_cast<HWND>(window->winId());
    if (!handle) return;

    // These values are available on Windows 10/11. Using the numeric values
    // keeps the project compatible with SDKs that predate their enum names.
    constexpr DWORD kUseImmersiveDarkMode = 20;
    constexpr DWORD kCaptionColor = 35;
    constexpr DWORD kTextColor = 36;
    constexpr DWORD kBorderColor = 34;
    const BOOL darkMode = TRUE;
    const COLORREF black = RGB(0, 0, 0);
    const COLORREF white = RGB(242, 242, 242);

    DwmSetWindowAttribute(handle, kUseImmersiveDarkMode,
                          &darkMode, sizeof(darkMode));
    DwmSetWindowAttribute(handle, kCaptionColor, &black, sizeof(black));
    DwmSetWindowAttribute(handle, kTextColor, &white, sizeof(white));
    DwmSetWindowAttribute(handle, kBorderColor, &black, sizeof(black));
}
#endif

static QString audioTrackLabel(const AudioTrackInfo& track)
{
    const QString title = QString::fromStdString(track.title);
    QString label = title.isEmpty()
        ? QString("Audio stream %1").arg(track.streamIndex)
        : title;
    QStringList details;
    if (track.language != "und")
        details << QString::fromStdString(track.language);
    if (!track.codecName.empty() && track.codecName != "unknown")
        details << QString::fromStdString(track.codecName);
    if (track.channelCount > 0)
        details << QString("%1 ch").arg(track.channelCount);
    if (track.sampleRate > 0)
        details << QString("%1 kHz").arg(track.sampleRate / 1000.0, 0, 'f', 1);
    if (track.isDefault) details << "Default";
    if (track.isCommentary) details << "Commentary";
    return details.isEmpty() ? label : label + " (" + details.join(", ") + ")";
}

static QString subtitleTrackLabel(const SubtitleTrackInfo& track)
{
    const QString title = QString::fromStdString(track.title);
    QString label = title.isEmpty()
        ? QString("Subtitle stream %1").arg(track.streamIndex)
        : title;
    QStringList details;
    if (track.language != "und")
        details << QString::fromStdString(track.language);
    if (!track.codecName.empty() && track.codecName != "unknown")
        details << QString::fromStdString(track.codecName);
    if (track.isDefault) details << "Default";
    if (track.isForced) details << "Forced";
    if (track.isHearingImpaired) details << "SDH";
    return details.isEmpty() ? label : label + " (" + details.join(", ") + ")";
}

static QString volumeIconFileFor(int value)
{
    if (value <= 0) return "volume-muted.svg";
    // On the slider's 0-200 normal range, 50 and 100 use distinct levels.
    return value <= 50 ? "volume-low.svg" : "volume-high.svg";
}

static QString findMatchingSubtitleFile(const QString& mediaFilePath)
{
    const QFileInfo mediaInfo(mediaFilePath);
    const QString baseName = mediaInfo.completeBaseName();
    if (baseName.isEmpty()) return {};

    const QDir folder = mediaInfo.dir();
    const QStringList extensions = { "srt", "ass", "ssa", "vtt" };
    for (const QString& extension : extensions)
    {
        const QString exactName = baseName + "." + extension;
        const QFileInfo exact(folder.filePath(exactName));
        if (exact.isFile()) return exact.absoluteFilePath();

        const QFileInfoList matches = folder.entryInfoList(
            { baseName + ".*." + extension }, QDir::Files, QDir::Name);
        if (!matches.isEmpty()) return matches.first().absoluteFilePath();
    }
    return {};
}

static void stylePlayerPopupMenu(QMenu& menu, const QString& heading = {})
{
    menu.setAttribute(Qt::WA_TranslucentBackground);
    menu.setAttribute(Qt::WA_NoSystemBackground);
    menu.setAutoFillBackground(false);
    QPalette palette = menu.palette();
    palette.setColor(QPalette::Window, Qt::transparent);
    palette.setColor(QPalette::Base, Qt::transparent);
    palette.setColor(QPalette::Text, QColor("#cecece"));
    palette.setColor(QPalette::Highlight, QColor("#3b6be0"));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    menu.setPalette(palette);
    menu.setStyleSheet(
        "QMenu {"
        " background: transparent; border: none; padding: 6px 0;"
        "}"
        "QMenu::item {"
        " min-width: 190px; padding: 7px 34px; margin: 0 4px;"
        " border-radius: 4px; font-size: 14px;"
        " color: #e9e9ec;"
        "}"
        "QMenu::item:selected { background: #3b6be0; color: #ffffff; }"
        "QMenu::item:disabled { color: #7d7d86; }"
        "QMenu::separator { height: 1px; background: #34343b; margin: 6px 12px; }"
        "QMenu::indicator { width: 8px; height: 8px; left: 14px; border-radius: 4px; }"
        "QMenu::indicator:checked { background: #6f9bff; }"
        "QMenu::right-arrow { width: 9px; height: 9px; margin-right: 8px; }");

    if (heading.isEmpty()) return;

    auto* title = new QLabel(heading.toUpper(), &menu);
    title->setStyleSheet(
        "color: #e9e9ec; font-size: 13px; font-weight: 700;"
        "letter-spacing: 1px; background: transparent; padding: 8px 11px 6px 11px;");
    auto* titleAction = new QWidgetAction(&menu);
    titleAction->setDefaultWidget(title);
    menu.addAction(titleAction);
}

QMenu* createPlayerMenu(QWidget* parent, const QString& heading)
{
    auto* menu = new GlassMenu(parent);
    stylePlayerPopupMenu(*menu, heading);
    return menu;
}

QMenu* createPlaylistMenu(QWidget* parent)
{
    QMenu* menu = createPlayerMenu(parent);
    menu->setStyleSheet(menu->styleSheet() +
        "QMenu { padding: 6px; }"
        "QMenu::item { min-width: 115px; min-height: 22px;"
        " padding: 8px 16px 8px 36px; margin: 2px 0;"
        " border-radius: 7px; font-size: 13px; icon-size: 16px; }"
        "QMenu::icon { left: 12px; }"
        "QMenu::item:selected { background: #3b6be0; color: #ffffff; }");
    return menu;
}

void positionPlaylistMenu(QMenu& menu, QWidget* anchor)
{
    if (!anchor) return;
    const QSize size = menu.sizeHint();
    QPoint pos = anchor->mapToGlobal(QPoint((anchor->width() - size.width()) / 2,
                                            anchor->height() + 5));
    if (QScreen* screen = anchor->screen())
    {
        const QRect bounds = screen->availableGeometry().adjusted(8, 8, -8, -8);
        if (pos.y() + size.height() > bounds.bottom() + 1)
            pos.setY(anchor->mapToGlobal(QPoint(0, -size.height() - 5)).y());
        pos.setX(qBound(bounds.left(), pos.x(), qMax(bounds.left(), bounds.right() - size.width() + 1)));
        pos.setY(qBound(bounds.top(), pos.y(), qMax(bounds.top(), bounds.bottom() - size.height() + 1)));
    }
    menu.exec(pos);
}

static void showPlayerPopup(QMenu& menu, QPushButton* anchor)
{
    if (!anchor) return;
    const QSize popupSize = menu.sizeHint();
    QRect allowed = anchor->window()->frameGeometry().adjusted(8, 8, -8, -8);
    QPoint position = anchor->mapToGlobal(QPoint(0, -popupSize.height() - 8));
    position.setX(std::clamp(position.x(), allowed.left(),
        std::max(allowed.left(), allowed.right() - popupSize.width() + 1)));
    position.setY(std::clamp(position.y(), allowed.top(),
        std::max(allowed.top(), allowed.bottom() - popupSize.height() + 1)));
    menu.exec(position);
}

>>>>>>> private/main
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_metadataLabel(nullptr)
    , m_videoWidget(nullptr)
    , m_engine(nullptr)
    , m_audioOutput(nullptr)
    , m_renderTimer(nullptr)
    , m_frameCount(0)
{
    setWindowTitle("SUM PLAYER");
    resize(1280, 720);
    setMinimumSize(640, 360);
    setStyleSheet("QMainWindow { background-color: #111111; }");
    setWindowIcon(QIcon(QDir(QCoreApplication::applicationDirPath()).filePath("assets/icon.ico")));
<<<<<<< HEAD
=======
#ifdef Q_OS_WIN
    applyBlackNativeCaptionBar(this);
#endif
>>>>>>> private/main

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

    m_playerScreen = new QWidget(this);
    m_playerScreen->setStyleSheet("background-color: #000000;");

    QStackedLayout* stackedLayout = new QStackedLayout(m_playerScreen);
    stackedLayout->setStackingMode(QStackedLayout::StackAll);
    stackedLayout->setContentsMargins(0, 0, 0, 0);

    m_playlistManager = new PlaylistManager();
    PlaylistStore::load(*m_playlistManager);

    m_homeScreen = new HomeScreen(m_playlistManager, this);
    connect(m_homeScreen, &HomeScreen::openFileRequested,
            this,       &MainWindow::onHomeOpenFileRequested);

    connect(m_homeScreen, &HomeScreen::playlistOpenRequested,
            this,    &MainWindow::onPlaylistOpenRequested);
    connect(m_homeScreen, &HomeScreen::playlistsChanged, this, [this]()
    {
        PlaylistStore::save(*m_playlistManager);
    });

    m_stack = new QStackedWidget(this);
    m_stack->addWidget(m_homeScreen);
    m_stack->addWidget(m_playerScreen);
    setCentralWidget(m_stack);

    m_appSettings = new AppSettings();

<<<<<<< HEAD
    m_settingsScreen = new SettingsScreen(m_appSettings, this);
    m_stack->addWidget(m_settingsScreen);

    connect(m_settingsScreen, &SettingsScreen::backRequested, this, &MainWindow::navigateBack);
=======
    m_themeManager = new ThemeManager();
    m_settingsScreen = new SettingsScreen(m_appSettings, m_themeManager, this);
    m_stack->addWidget(m_settingsScreen);

    connect(m_settingsScreen, &SettingsScreen::backRequested, this, &MainWindow::navigateBack);
    connect(m_settingsScreen, &SettingsScreen::themeSelected, this, &MainWindow::applyTheme);
>>>>>>> private/main

    connect(m_settingsScreen, &SettingsScreen::subtitleFontScaleChanged, this, [this](double scale)
    {
        m_engine->setSubtitleFontScale(scale);
    });

    m_playlistDetailScreen = new PlaylistDetailScreen(m_playlistManager, this);
    m_stack->addWidget(m_playlistDetailScreen);

    connect(m_playlistDetailScreen, &PlaylistDetailScreen::playlistsChanged, this, [this]()
    {
        PlaylistStore::save(*m_playlistManager);
<<<<<<< HEAD
=======
        m_homeScreen->refreshPlaylists();
>>>>>>> private/main
    });
    connect(m_playlistDetailScreen, &PlaylistDetailScreen::backRequested,
            this, &MainWindow::navigateBack);

    connect(m_playlistDetailScreen, &PlaylistDetailScreen::playRequested,
            this, &MainWindow::onPlaylistItemPlayRequested);

    setCentralWidget(m_stack);

    m_stack->setCurrentWidget(m_homeScreen);

    m_videoWidget = new VideoWidget(this);
    m_videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    stackedLayout->addWidget(m_videoWidget);

    m_controlsOverlay = new QWidget(m_playerScreen);
    m_controlsOverlay->setAttribute(Qt::WA_NoSystemBackground);
    m_controlsOverlay->setStyleSheet("background: transparent;");
<<<<<<< HEAD

    QVBoxLayout* overlayLayout = new QVBoxLayout(m_controlsOverlay);
=======
    m_controlsOverlayOpacity = new QGraphicsOpacityEffect(m_controlsOverlay);
    m_controlsOverlayOpacity->setOpacity(1.0);
    m_controlsOverlay->setGraphicsEffect(m_controlsOverlayOpacity);
    m_controlsOverlayFade = new QPropertyAnimation(
        m_controlsOverlayOpacity, "opacity", this);
    connect(m_controlsOverlayFade, &QPropertyAnimation::finished, this, [this]()
    {
        if (m_controlsOverlayShouldHide && m_controlsOverlay &&
            m_controlsOverlayOpacity && m_controlsOverlayOpacity->opacity() <= 0.001)
        {
            m_controlsOverlay->hide();
            setPlaybackCursorHidden(true);
        }
    });

    QVBoxLayout* overlayLayout = new QVBoxLayout(m_controlsOverlay);
    m_controlsOverlayLayout = overlayLayout;
>>>>>>> private/main
    overlayLayout->setContentsMargins(0, 0, 0, 0);
    overlayLayout->setSpacing(0);

    m_topBar = new QWidget(m_controlsOverlay);
<<<<<<< HEAD
    m_topBar->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        " stop:0 rgba(0,0,0,180), stop:1 rgba(0,0,0,0));"
    );
=======
    m_topBar->setAttribute(Qt::WA_TranslucentBackground);
    m_topBar->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        " stop:0 rgba(255,255,255,38), stop:1 rgba(255,255,255,12));"
        "border-bottom: 1px solid rgba(255,255,255,42);");
>>>>>>> private/main

    QHBoxLayout* topBarLayout = new QHBoxLayout(m_topBar);
    topBarLayout->setContentsMargins(25, 20, 25, 40);

    m_backButton = new QPushButton(m_topBar);
    m_backButton->setIcon(QIcon(iconPath("back.svg")));
<<<<<<< HEAD
    m_backButton->setIconSize(QSize(22, 22));
=======
    m_backButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_backButton->setFixedSize(36, 36);
    m_backButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );

    m_titleLabel = new QLabel("File Title", m_topBar);
<<<<<<< HEAD
    m_titleLabel->setStyleSheet("color:rgba(255, 255, 255, 0.51); font-size: 36px; font-weight: bold; background: transparent;");
=======
    m_titleLabel->setStyleSheet(
        "color: white; font-size: 28px; font-weight: 650;"
        "background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        " stop:0 rgba(255,255,255,54), stop:1 rgba(255,255,255,18));"
        "border: 1px solid rgba(255,255,255,58); border-radius: 12px;"
        "padding: 7px 14px;");

    // Keep decoder status outside theme-owned controls so custom themes do
    // not destroy the diagnostic indicator when replacing their control tree.
    m_qualityBadgeLabel = new QLabel("Decoder: checking", m_controlsOverlay);
    m_qualityBadgeLabel->setStyleSheet(
        "color: white; background: rgba(0,0,0,150); border-radius: 10px;"
        "padding: 5px 10px; font-size: 12px; font-weight: 600;");
    m_qualityBadgeLabel->setVisible(false);
>>>>>>> private/main

    QVBoxLayout* topTextColumn = new QVBoxLayout();
    topTextColumn->addWidget(m_backButton, 0, Qt::AlignLeft);
    topTextColumn->addWidget(m_titleLabel, 0, Qt::AlignLeft);

    topBarLayout->addLayout(topTextColumn);
    topBarLayout->addStretch();

    m_bottomBar = new QWidget(m_controlsOverlay);
    m_bottomBar->setStyleSheet(
        "background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        " stop:0 rgba(0,0,0,0), stop:1 rgba(0,0,0,190));"
    );

    QVBoxLayout* bottomBarLayout = new QVBoxLayout(m_bottomBar);
    bottomBarLayout->setContentsMargins(25, 40, 25, 15);
    bottomBarLayout->setSpacing(8);

    m_progressSlider = new ClickableSlider(Qt::Horizontal, m_bottomBar);
    m_progressSlider->setStyle(QStyleFactory::create("Fusion"));
    m_progressSlider->setRange(0, 1000);
    m_progressSlider->setValue(0);
<<<<<<< HEAD
    m_progressSlider->setStyleSheet(
        "QSlider { background: transparent; }"
        "QSlider::groove:horizontal {"
        "  height: 4px;"
        "  background: rgba(255, 255, 255, 0.51);"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
        "QSlider::handle:horizontal {"
        "  width: 10px;"
        "  height: 10px;"
        "  margin: -3px 0;"
        "  background: #e6e6e6;"
        "  border: none;"
        "  border-radius: 5px;"
        "}"
        "QSlider::sub-page:horizontal {"
        "  background: rgba(255, 255, 255, 0.51);"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
        "QSlider::add-page:horizontal {"
        "  background: rgba(255, 255, 255, 0.51);"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
    );
=======
    m_progressSlider->setProgressAppearance(
        QColor(255, 255, 255, 18), QColor("#ff375f"), QColor("#ffffff"), 5, 7, 14);
>>>>>>> private/main

    m_currentTimeLabel = new QLabel("0:00:00", m_bottomBar);
    m_currentTimeLabel->setStyleSheet("color: #cccccc; font-size: 12px; background: transparent;");

    m_totalTimeLabel = new QLabel("0:00:00", m_bottomBar);
    m_totalTimeLabel->setStyleSheet("color: #cccccc; font-size: 12px; background: transparent;");

    QHBoxLayout* progressRow = new QHBoxLayout();
    progressRow->addWidget(m_currentTimeLabel);
    progressRow->addWidget(m_progressSlider);
    progressRow->addWidget(m_totalTimeLabel);

    m_playPauseButton = new QPushButton(m_bottomBar);
    m_playPauseButton->setIcon(QIcon(iconPath("pause.svg")));
<<<<<<< HEAD
    m_playPauseButton->setIconSize(QSize(18, 18));
=======
    m_playPauseButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_playPauseButton->setFixedSize(36, 36);
    m_playPauseButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );
    m_playPauseButton->setEnabled(false);

    m_previousButton = new QPushButton(m_bottomBar);
    m_previousButton->setIcon(QIcon(iconPath("skip-back.svg")));
<<<<<<< HEAD
    m_previousButton->setIconSize(QSize(18, 18));
=======
    m_previousButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_previousButton->setFixedSize(36, 36);
    m_previousButton->setEnabled(false);
    m_previousButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
        "QPushButton:disabled { opacity: 0.4; }"
    );

    m_nextButton = new QPushButton(m_bottomBar);
    m_nextButton->setIcon(QIcon(iconPath("skip-forward.svg")));
<<<<<<< HEAD
    m_nextButton->setIconSize(QSize(18, 18));
=======
    m_nextButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_nextButton->setFixedSize(36, 36);
    m_nextButton->setEnabled(false);
    m_nextButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
        "QPushButton:disabled { opacity: 0.4; }"
    );

    m_volumeIconButton = new QPushButton(m_bottomBar);
<<<<<<< HEAD
    m_volumeIconButton->setIcon(QIcon(iconPath(m_appSettings->getDefaultVolume() > 0 ? "volume.svg" : "volume-mute.svg")));
    m_volumeIconButton->setIconSize(QSize(18, 18));
=======
    updateVolumeIcon(m_appSettings->getDefaultVolume());
>>>>>>> private/main
    m_volumeIconButton->setFixedSize(36, 36);
    m_volumeIconButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );
    connect(m_volumeIconButton, &QPushButton::clicked, this, &MainWindow::onVolumeIconClicked);

<<<<<<< HEAD
    m_volumeSlider = new QSlider(Qt::Horizontal, m_bottomBar);
    m_volumeSlider->setFixedWidth(100);
    m_volumeSlider->setRange(0, 400);
    m_volumeSlider->setValue(m_appSettings->getDefaultVolume());
    m_volumeSlider->setStyleSheet(
        "QSlider {"
        "  background: transparent;"
        "}"
        "QSlider::groove:horizontal {"
        "  height: 4px;"
        "  background: #444444;"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
        "QSlider::handle:horizontal {"
        "  width: 12px;"
        "  height: 12px;"
        "  margin: -4px 0;"
        "  background: #ffffff;"
        "  border: none;"
        "  border-radius: 6px;"
        "}"
        "QSlider::sub-page:horizontal {"
        "  background: #6a6a6a;"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
        "QSlider::add-page:horizontal {"
        "  background: #444444;"
        "  border: none;"
        "  border-radius: 2px;"
        "}"
    );

    m_subtitleTrackButton = new QPushButton(m_bottomBar);
    m_subtitleTrackButton->setIcon(QIcon(iconPath("subtitles.svg")));
    m_subtitleTrackButton->setIconSize(QSize(18, 18));
=======
    m_volumeSlider = new ClickableSlider(Qt::Horizontal, m_bottomBar);
    m_volumeSlider->setFixedWidth(100);
    m_volumeSlider->setRange(0, 400);
    m_volumeSlider->setValue(m_appSettings->getDefaultVolume());
    if (auto* volumeSlider = qobject_cast<ClickableSlider*>(m_volumeSlider))
        volumeSlider->setProgressAppearance(
            QColor(255, 255, 255, 18), QColor("#ffffff"), QColor("#ffffff"), 4, 6, 12);

    m_subtitleTrackButton = new QPushButton(m_bottomBar);
    m_subtitleTrackButton->setIcon(QIcon(iconPath("subtitles.svg")));
    m_subtitleTrackButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_subtitleTrackButton->setFixedSize(36, 36);
    m_subtitleTrackButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );

    m_audioTrackButton = new QPushButton(m_bottomBar);
    m_audioTrackButton->setIcon(QIcon(iconPath("audio.svg")));
<<<<<<< HEAD
    m_audioTrackButton->setIconSize(QSize(18, 18));
=======
    m_audioTrackButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_audioTrackButton->setFixedSize(36, 36);
    m_audioTrackButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );

    m_loopButton = new QPushButton(m_bottomBar);
    m_loopButton->setIcon(QIcon(iconPath("loop.svg")));
<<<<<<< HEAD
    m_loopButton->setIconSize(QSize(18, 18));
=======
    m_loopButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_loopButton->setFixedSize(36, 36);
    m_loopButton->setCheckable(true);
    m_loopButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
        "QPushButton:checked { background: rgba(255,255,255,40); border-radius: 18px; }"
    );

    m_aspectRatioButton = new QPushButton(m_bottomBar);
    m_aspectRatioButton->setIcon(QIcon(iconPath("aspect-ratio.svg")));
<<<<<<< HEAD
    m_aspectRatioButton->setIconSize(QSize(18, 18));
=======
    m_aspectRatioButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_aspectRatioButton->setFixedSize(36, 36);
    m_aspectRatioButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );

    m_fullscreenButton = new QPushButton(m_bottomBar);
    m_fullscreenButton->setIcon(QIcon(iconPath("fullscreen.svg")));
<<<<<<< HEAD
    m_fullscreenButton->setIconSize(QSize(18, 18));
=======
    m_fullscreenButton->setIconSize(QSize(20, 20));
>>>>>>> private/main
    m_fullscreenButton->setFixedSize(36, 36);
    m_fullscreenButton->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background: rgba(255,255,255,20); border-radius: 18px; }"
    );
    connect(m_fullscreenButton, &QPushButton::clicked, this, &MainWindow::toggleFullscreen);

    QHBoxLayout* controlsRow = new QHBoxLayout();
    controlsRow->addWidget(m_previousButton);
    controlsRow->addWidget(m_playPauseButton);
    controlsRow->addWidget(m_nextButton);
    controlsRow->addSpacing(15);
    controlsRow->addWidget(m_volumeIconButton);
    controlsRow->addWidget(m_volumeSlider);
    controlsRow->addStretch();
    controlsRow->addWidget(m_subtitleTrackButton);
    controlsRow->addWidget(m_audioTrackButton);
    controlsRow->addWidget(m_loopButton);
    controlsRow->addWidget(m_aspectRatioButton);
    controlsRow->addWidget(m_fullscreenButton);

    bottomBarLayout->addLayout(progressRow);
    bottomBarLayout->addLayout(controlsRow);

<<<<<<< HEAD
    QWidget* middleSpacer = new QWidget(m_controlsOverlay);
    middleSpacer->setAttribute(Qt::WA_TransparentForMouseEvents);
    middleSpacer->setStyleSheet("background: transparent;");

    overlayLayout->addWidget(m_topBar);
    overlayLayout->addWidget(middleSpacer, 1);
=======
    // Kept as a member so a declarative theme can hide it instead of
    // deleting it (see rebuildPlayerControls).
    m_middleSpacer = new QWidget(m_controlsOverlay);
    m_middleSpacer->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_middleSpacer->setStyleSheet("background: transparent;");

    overlayLayout->addWidget(m_topBar);
    overlayLayout->addWidget(m_middleSpacer, 1);
>>>>>>> private/main
    overlayLayout->addWidget(m_bottomBar);

    stackedLayout->addWidget(m_controlsOverlay);
    m_controlsOverlay->raise();

<<<<<<< HEAD
=======

>>>>>>> private/main
    m_playerScreen->setMouseTracking(true);
    m_videoWidget->setMouseTracking(true);
    m_controlsOverlay->setMouseTracking(true);
    m_topBar->setMouseTracking(true);
    m_bottomBar->setMouseTracking(true);

    m_playerScreen->installEventFilter(this);
    m_videoWidget->installEventFilter(this);
    m_controlsOverlay->installEventFilter(this);
    m_topBar->installEventFilter(this);
    m_bottomBar->installEventFilter(this);

    m_metadataLabel = new QLabel("No file open.", this);
    m_metadataLabel->setStyleSheet(
        "QLabel { color: #888888; font-size: 12px; }"
    );
    m_metadataLabel->hide();

    m_hideControlsTimer = new QTimer(this);
    m_hideControlsTimer->setInterval(2000);
    m_hideControlsTimer->setSingleShot(true);
    connect(m_hideControlsTimer, &QTimer::timeout, this, &MainWindow::hideControlsOverlay);

<<<<<<< HEAD
    m_renderTimer = new QTimer(this);
    m_renderTimer->setInterval(1);
    m_progressTimer = new QTimer(this);
    m_progressTimer->setInterval(250);
=======
    m_pausedTitleTimer = new QTimer(this);
    m_pausedTitleTimer->setSingleShot(true);
    m_pausedTitleTimer->setInterval(15000);
    connect(m_pausedTitleTimer, &QTimer::timeout,
            this, &MainWindow::showPausedTitleOverlay);

    m_renderTimer = new QTimer(this);
    // 8 ms keeps the GUI responsive for high frame rates without a 1 ms
    // busy timer monopolizing time needed by FFmpeg decoding and audio.
    m_renderTimer->setInterval(8);
    m_progressTimer = new QTimer(this);
    m_progressTimer->setInterval(250);
    m_liveScrubTimer = new QTimer(this);
    // VLC's seek slider throttles drag seeks; 180 ms remains responsive
    // while giving this single-decoder engine time to recover each target.
    m_liveScrubTimer->setInterval(180);
>>>>>>> private/main

    connect(m_homeScreen, &HomeScreen::settingsRequested, this, [this]()
    {
        navigateTo(m_settingsScreen);
    });

    connect(m_renderTimer, &QTimer::timeout,
            this,          &MainWindow::onRenderFrame);
    
    connect(m_progressTimer, &QTimer::timeout,
            this,             &MainWindow::onProgressUpdateTick);
<<<<<<< HEAD
=======
    connect(m_liveScrubTimer, &QTimer::timeout,
            this, &MainWindow::onLiveScrubTick);
>>>>>>> private/main

    connect(m_playPauseButton, &QPushButton::clicked,
            this,       &MainWindow::onPlayPauseClicked);

    connect(m_volumeSlider, &QSlider::valueChanged,
            this,      &MainWindow::onVolumeChanged);

    connect(m_progressSlider, &QSlider::sliderPressed,
            this,       &MainWindow::onSeekSliderPressed);

    connect(m_progressSlider, &QSlider::sliderReleased,
            this,     &MainWindow::onSeekSliderReleased);

    connect(m_backButton, &QPushButton::clicked,
        this,          &MainWindow::onBackClicked);

<<<<<<< HEAD
    connect(m_audioTrackButton, &QPushButton::clicked, this, [this]()
    {
        auto tracks = m_engine->getAudioTracks();
        if (tracks.empty()) return;

        QMenu menu(this);
        menu.setStyleSheet(kMenuStyle);

        int current = m_engine->getCurrentAudioStreamIndex();

        for (const auto& t : tracks)
        {
            QString label = QString("Track %1 (%2, %3)")
                .arg(t.streamIndex)
                .arg(QString::fromStdString(t.language))
                .arg(QString::fromStdString(t.codecName));

            QAction* action = menu.addAction(label);
            action->setCheckable(true);
            action->setChecked(t.streamIndex == current);

            connect(action, &QAction::triggered, this, [this, t]()
            {
                onAudioTrackSelected(t.streamIndex);
            });
        }
        menu.exec(m_audioTrackButton->mapToGlobal(QPoint(0, -menu.sizeHint().height())));
    });

    connect(m_subtitleTrackButton, &QPushButton::clicked, this, [this]()
    {
        auto tracks = m_engine->getSubtitleTracks();

        QMenu menu(this);
        menu.setStyleSheet(kMenuStyle);

        int current = m_engine->getCurrentSubtitleStreamIndex();

        QAction* offAction = menu.addAction("Off");
        offAction->setCheckable(true);
        offAction->setChecked(current < 0);
        connect(offAction, &QAction::triggered, this, [this]()
        {
            onSubtitleTrackSelected(-1);
        });

        menu.addSeparator();

        for (const auto& t : tracks)
        {
            QString label = QString("Track %1 (%2, %3)")
                .arg(t.streamIndex)
                .arg(QString::fromStdString(t.language))
                .arg(QString::fromStdString(t.codecName));

            QAction* action = menu.addAction(label);
            action->setCheckable(true);
            action->setChecked(t.streamIndex == current);

            connect(action, &QAction::triggered, this, [this, t]()
            {
                onSubtitleTrackSelected(t.streamIndex);
            });
        }

        menu.addSeparator();
        QAction* loadFileAction = menu.addAction("Load Subtitle File...");
        connect(loadFileAction, &QAction::triggered, this, &MainWindow::onLoadSubtitleFileClicked);

        menu.exec(m_subtitleTrackButton->mapToGlobal(QPoint(0, -menu.sizeHint().height())));
    });

    connect(m_aspectRatioButton, &QPushButton::clicked, this, [this]()
    {
        QMenu menu(this);
        menu.setStyleSheet(kMenuStyle);

        struct Option { QString label; AspectRatioMode mode; };
        Option options[] = {
            { "Fit (Default)", AspectRatioMode::Fit },
            { "Fill", AspectRatioMode::Fill },
            { "16:9", AspectRatioMode::Ratio_16_9 },
            { "4:3", AspectRatioMode::Ratio_4_3 },
            { "1:1", AspectRatioMode::Ratio_1_1 },
            { "2.35:1 (Cinemascope)", AspectRatioMode::Ratio_2_35_1 }
        };

        AspectRatioMode current = m_videoWidget->getAspectRatioMode();

        for (const auto& opt : options)
        {
            QAction* action = menu.addAction(opt.label);
            action->setCheckable(true);
            action->setChecked(opt.mode == current);

            AspectRatioMode mode = opt.mode;
            connect(action, &QAction::triggered, this, [this, mode]()
            {
                m_videoWidget->setAspectRatioMode(mode);
            });
        }

        menu.exec(m_aspectRatioButton->mapToGlobal(QPoint(0, -menu.sizeHint().height())));
    });
=======
    connect(m_audioTrackButton, &QPushButton::clicked,
            this, &MainWindow::openAudioMenu);

    connect(m_subtitleTrackButton, &QPushButton::clicked,
            this, &MainWindow::openSubtitleMenu);

    connect(m_aspectRatioButton, &QPushButton::clicked,
            this, &MainWindow::openAspectRatioMenu);
>>>>>>> private/main

    connect(m_loopButton, &QPushButton::toggled, this, [this](bool checked)
    {
        m_engine->setLoopEnabled(checked);
    });

    connect(m_previousButton, &QPushButton::clicked, this, &MainWindow::onPreviousClicked);
    connect(m_nextButton, &QPushButton::clicked, this, &MainWindow::onNextClicked);

    m_engine      = new PlaybackEngine();
    m_engine->setErrorCallback([this](PlaybackEngine::ErrorSeverity severity, const std::string& message)
    {
        QString text = QString::fromStdString(message);

        QMetaObject::invokeMethod(this, [this, severity, text]()
        {
            if (severity == PlaybackEngine::ErrorSeverity::Error)
            {
                QMessageBox::critical(this, "Playback Error", text);
            }
            else if (severity == PlaybackEngine::ErrorSeverity::Warning)
            {
                QMessageBox::warning(this, "Warning", text);
            }
            else
            {
                m_metadataLabel->setText(text);
            }
        }, Qt::QueuedConnection);
    });

    m_audioOutput = new AudioOutput(this);

<<<<<<< HEAD
=======
    // Snapshot the built-in widgets. A declarative theme overwrites the
    // m_xxx control pointers (see bindRoles), so restoreLegacyControls()
    // uses this to point them back at the built-in widgets later.
    m_legacyControls.back          = m_backButton;
    m_legacyControls.playPause     = m_playPauseButton;
    m_legacyControls.previous      = m_previousButton;
    m_legacyControls.next          = m_nextButton;
    m_legacyControls.volumeIcon    = m_volumeIconButton;
    m_legacyControls.subtitleTrack = m_subtitleTrackButton;
    m_legacyControls.audioTrack    = m_audioTrackButton;
    m_legacyControls.loop          = m_loopButton;
    m_legacyControls.aspectRatio   = m_aspectRatioButton;
    m_legacyControls.fullscreen    = m_fullscreenButton;
    m_legacyControls.title         = m_titleLabel;
    m_legacyControls.currentTime   = m_currentTimeLabel;
    m_legacyControls.totalTime     = m_totalTimeLabel;
    m_legacyControls.progress      = m_progressSlider;
    m_legacyControls.volume        = m_volumeSlider;

    applyTheme(QString::fromStdString(m_appSettings->getThemeId()));

    m_playbackFeedbackLabel = new QLabel(m_playerScreen);
    m_playbackFeedbackLabel->setFixedSize(48, 64);
    m_playbackFeedbackLabel->setAlignment(Qt::AlignCenter);
    m_playbackFeedbackLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_playbackFeedbackLabel->setStyleSheet("QLabel { background: transparent; border: none; }");
    m_volumeFeedbackPercent = new QLabel(m_playbackFeedbackLabel);
    m_volumeFeedbackPercent->setAlignment(Qt::AlignCenter);
    m_volumeFeedbackPercent->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_volumeFeedbackPercent->setStyleSheet(
        "QLabel { color: rgba(202, 199, 199, 219); background: transparent; border: none; font-size: 14px; font-weight: 600; }");
    m_volumeFeedbackPercent->hide();
    m_playbackFeedbackOpacity =
        new QGraphicsOpacityEffect(m_playbackFeedbackLabel);
    m_playbackFeedbackOpacity->setOpacity(0.0);
    m_playbackFeedbackLabel->setGraphicsEffect(m_playbackFeedbackOpacity);
    m_playbackFeedbackAnimation =
        new QPropertyAnimation(m_playbackFeedbackOpacity, "opacity", this);
    m_playbackFeedbackAnimation->setDuration(1000);
    m_playbackFeedbackAnimation->setKeyValueAt(0.0, 0.0);
    m_playbackFeedbackAnimation->setKeyValueAt(0.18, 1.0);
    m_playbackFeedbackAnimation->setKeyValueAt(0.58, 1.0);
    m_playbackFeedbackAnimation->setEndValue(0.0);
    connect(m_playbackFeedbackAnimation, &QPropertyAnimation::finished,
            m_playbackFeedbackLabel, &QWidget::hide);
    m_playbackFeedbackLabel->hide();

    m_pausedTitleOverlay = new QLabel(m_playerScreen);
    m_pausedTitleOverlay->setWordWrap(true);
    m_pausedTitleOverlay->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_pausedTitleOverlay->setContentsMargins(40, 0, 40, 0);
    m_pausedTitleOverlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_pausedTitleOverlay->setStyleSheet(
        "QLabel { color: white; background: rgba(0, 0, 0, 175);"
        " border: none;"
        " font-size: 36px; font-weight: 600; }");
    m_pausedTitleOverlay->hide();

    installKeyboardShortcutFilterRecursive(m_playerScreen);

    if (m_appSettings->rememberLastVideo())
    {
        const QString lastFile = m_appSettings->lastVideo();
        if (!lastFile.isEmpty() && QFileInfo(lastFile).isFile())
        {
            QTimer::singleShot(0, this, [this, lastFile]()
            {
                if (!m_engine->isOpen())
                    beginPlayback(lastFile, QFileInfo(lastFile).fileName());
            });
        }
    }

>>>>>>> private/main
}

MainWindow::~MainWindow()
{
    stopPlayback();
    PlaylistStore::save(*m_playlistManager);
    delete m_engine;
    delete m_playlistManager;
<<<<<<< HEAD
    delete m_appSettings;
}

=======
    delete m_themeManager;
    delete m_appSettings;
}

void MainWindow::applyTheme(const QString& themeId)
{
    m_themeManager->setActiveThemeById(themeId);
    const PlayerTheme& theme = m_themeManager->getActiveTheme();
    m_appSettings->setThemeId(theme.id.toStdString());
    rebuildPlayerControls(theme);
}

void MainWindow::rebuildPlayerControls(const PlayerTheme& theme)
{
    cancelTitleOpenFade();

    const bool wasDeclarative = !m_declarativeRoot.isNull();
    if (m_declarativeRoot)
    {
        m_controlsOverlayLayout->removeWidget(m_declarativeRoot);
        m_declarativeRoot->hide();
        m_declarativeRoot->deleteLater();
        m_declarativeRoot = nullptr;
    }

    // A root node is the fully declarative player overlay. Widgets without a
    // recognized role remain decorative; bindRoles connects only safe roles.
    if (!theme.rootNode.isEmpty())
    {
        // Hide (never delete) the built-in bars: they own the built-in
        // controls, which we restore if the user switches back.
        m_topBar->hide();
        m_middleSpacer->hide();
        m_bottomBar->hide();

        QMap<QString, QWidget*> roles;
        QWidget* root = UIWidgetFactory::build(theme.rootNode, m_controlsOverlay, roles);
        m_declarativeRoot = root;
        m_controlsOverlayLayout->addWidget(root, 1);
        bindRoles(roles);
        installHoverTrackingRecursive(root);
        return;
    }

    // Built-in layout. Re-point every control member at the built-in widgets
    // (a previous declarative theme may have overwritten them).
    restoreLegacyControls(wasDeclarative);

    if (QLayout* oldLayout = m_bottomBar->layout())
    {
        while (QLayoutItem* item = oldLayout->takeAt(0)) delete item;
        delete oldLayout;
    }

    auto* barLayout = new QVBoxLayout(m_bottomBar);
    barLayout->setContentsMargins(25, 40, 25, 15);
    barLayout->setSpacing(8);

    auto addProgressRow = [this](QBoxLayout* layout)
    {
        layout->addWidget(m_currentTimeLabel);
        layout->addWidget(m_progressSlider, 1);
        layout->addWidget(m_totalTimeLabel);
    };
    auto addPlayback = [this](QBoxLayout* layout)
    {
        layout->addWidget(m_previousButton);
        layout->addWidget(m_playPauseButton);
        layout->addWidget(m_nextButton);
    };
    auto addOptions = [this](QBoxLayout* layout)
    {
        layout->addWidget(m_volumeIconButton);
        layout->addWidget(m_volumeSlider);
        layout->addWidget(m_subtitleTrackButton);
        layout->addWidget(m_audioTrackButton);
        layout->addWidget(m_loopButton);
        layout->addWidget(m_aspectRatioButton);
        layout->addWidget(m_fullscreenButton);
    };

    if (theme.controlLayout == PlayerTheme::ControlLayout::Compact)
    {
        auto* row = new QHBoxLayout();
        addProgressRow(row);
        addPlayback(row);
        addOptions(row);
        barLayout->addLayout(row);
    }
    else
    {
        auto* progressRow = new QHBoxLayout();
        addProgressRow(progressRow);
        barLayout->addLayout(progressRow);

        if (theme.controlLayout == PlayerTheme::ControlLayout::Stacked)
        {
            auto* playbackRow = new QHBoxLayout();
            playbackRow->addStretch();
            addPlayback(playbackRow);
            playbackRow->addStretch();
            auto* optionsRow = new QHBoxLayout();
            optionsRow->addStretch();
            addOptions(optionsRow);
            optionsRow->addStretch();
            barLayout->addLayout(playbackRow);
            barLayout->addLayout(optionsRow);
        }
        else
        {
            auto* controlsRow = new QHBoxLayout();
            if (theme.controlLayout == PlayerTheme::ControlLayout::Centered) controlsRow->addStretch();
            addPlayback(controlsRow);
            controlsRow->addSpacing(15);
            addOptions(controlsRow);
            if (theme.controlLayout == PlayerTheme::ControlLayout::Centered) controlsRow->addStretch();
            else controlsRow->insertStretch(5);
            barLayout->addLayout(controlsRow);
        }
    }
    applyThemeStyling(theme);
}

void MainWindow::restoreLegacyControls(bool resync)
{
    const LegacyControls& c = m_legacyControls;
    m_backButton          = c.back;
    m_playPauseButton     = c.playPause;
    m_previousButton      = c.previous;
    m_nextButton          = c.next;
    m_volumeIconButton    = c.volumeIcon;
    m_subtitleTrackButton = c.subtitleTrack;
    m_audioTrackButton    = c.audioTrack;
    m_loopButton          = c.loop;
    m_aspectRatioButton   = c.aspectRatio;
    m_fullscreenButton    = c.fullscreen;
    m_titleLabel          = c.title;
    m_currentTimeLabel    = c.currentTime;
    m_totalTimeLabel      = c.totalTime;
    m_progressSlider      = c.progress;
    m_volumeSlider        = c.volume;

    m_topBar->show();
    m_middleSpacer->show();
    m_bottomBar->show();

    // At startup the built-in widgets are already in the right state. After
    // a declarative theme they went stale, so bring them back in sync.
    if (!resync) return;

    m_titleLabel->setText(m_currentTitleText);
    m_volumeSlider->setValue(m_currentVolumeValue);
    m_displayedVolumeIconName.clear();
    updateVolumeIcon(m_currentVolumeValue);

    const bool hasMedia = m_engine && (m_engine->isPlaying() || m_engine->isPaused());
    m_playPauseButton->setEnabled(hasMedia);
    m_playPauseButton->setIcon(QIcon(iconPath(
        m_engine && m_engine->isPaused() ? "play.svg" : "pause.svg")));
}

void MainWindow::applyThemeStyling(const PlayerTheme& theme)
{
    const QString family = theme.fontFamily.isEmpty() ? QString() : "font-family: '" + theme.fontFamily + "';";
    m_playerScreen->setStyleSheet("background-color: " + theme.backgroundColor + ";");
    m_bottomBar->setStyleSheet("background: " + theme.overlayColor + ";");
    m_titleLabel->setStyleSheet(
        "color: white; font-size: 28px; font-weight: 650;"
        "background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        " stop:0 rgba(255,255,255,54), stop:1 rgba(255,255,255,18));"
        "border: 1px solid rgba(255,255,255,58); border-radius: 12px;"
        "padding: 7px 14px; " + family);
    m_currentTimeLabel->setStyleSheet("color: " + theme.secondaryColor + "; font-size: 12px; background: transparent; " + family);
    m_totalTimeLabel->setStyleSheet("color: " + theme.secondaryColor + "; font-size: 12px; background: transparent; " + family);

    m_progressSlider->setStyleSheet("QSlider { background: transparent; border: none; }");
    m_progressSlider->setProgressAppearance(
        QColor(255, 255, 255, 18), QColor(theme.accentColor),
        QColor("#ffffff"), 5, 7, 14);
    m_volumeSlider->setStyleSheet("QSlider { background: transparent; border: none; }");
    if (auto* volumeSlider = qobject_cast<ClickableSlider*>(m_volumeSlider))
        volumeSlider->setProgressAppearance(
            QColor(255, 255, 255, 18), QColor(theme.accentColor),
            QColor("#ffffff"), 4, 6, 12);

    const QString buttonStyle = QString(
        "QPushButton { background: transparent; border: none; border-radius: %1px; }"
        "QPushButton:hover { background: %2; }"
        "QPushButton:checked { background: %3; }")
        .arg(theme.borderRadius)
        .arg(theme.secondaryColor + "40")
        .arg(theme.primaryColor + "55");
    for (QPushButton* button : { m_backButton, m_previousButton, m_playPauseButton, m_nextButton,
                                m_volumeIconButton, m_subtitleTrackButton, m_audioTrackButton,
                                m_loopButton, m_aspectRatioButton, m_fullscreenButton })
        button->setStyleSheet(buttonStyle);
}

void MainWindow::bindRoles(const QMap<QString, QWidget*>& roles)
{
    auto button = [&roles](const QString& role) { return qobject_cast<QPushButton*>(roles.value(role)); };
    auto label = [&roles](const QString& role) { return qobject_cast<QLabel*>(roles.value(role)); };
    auto slider = [&roles](const QString& role) { return qobject_cast<QSlider*>(roles.value(role)); };

    m_backButton = button("backButton");
    m_playPauseButton = button("playPause");
    m_previousButton = button("previous");
    m_nextButton = button("next");
    m_volumeIconButton = button("volumeIcon");
    m_subtitleTrackButton = button("subtitleTrack");
    m_audioTrackButton = button("audioTrack");
    m_loopButton = button("loop");
    m_aspectRatioButton = button("aspectRatio");
    m_fullscreenButton = button("fullscreen");
    m_titleLabel = label("titleLabel");
    m_currentTimeLabel = label("currentTime");
    m_totalTimeLabel = label("totalTime");
    m_progressSlider = qobject_cast<ClickableSlider*>(slider("progressSlider"));
    m_volumeSlider = slider("volumeSlider");

    for (QPushButton* control : { m_backButton, m_playPauseButton,
                                  m_previousButton, m_nextButton,
                                  m_volumeIconButton, m_subtitleTrackButton,
                                  m_audioTrackButton, m_loopButton,
                                  m_aspectRatioButton, m_fullscreenButton })
    {
        if (control) control->setIconSize(QSize(20, 20));
    }

    if (!m_backButton || !m_playPauseButton || !m_progressSlider || !m_volumeSlider ||
        !m_titleLabel || !m_currentTimeLabel || !m_totalTimeLabel)
    {
        QMessageBox::warning(this, "Invalid Player Theme",
            "The theme is missing a required player-control role. The affected controls will not work.");
        return;
    }

    m_titleLabel->setText(m_currentTitleText);
    m_volumeSlider->setValue(m_currentVolumeValue);
    m_displayedVolumeIconName.clear();
    updateVolumeIcon(m_currentVolumeValue);
    m_playPauseButton->setEnabled(m_engine && (m_engine->isPlaying() || m_engine->isPaused()));
    connect(m_backButton, &QPushButton::clicked, this, &MainWindow::onBackClicked);
    connect(m_playPauseButton, &QPushButton::clicked, this, &MainWindow::onPlayPauseClicked);
    connect(m_progressSlider, &QSlider::sliderPressed, this, &MainWindow::onSeekSliderPressed);
    connect(m_progressSlider, &QSlider::sliderReleased, this, &MainWindow::onSeekSliderReleased);
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::onVolumeChanged);
    if (m_volumeIconButton) connect(m_volumeIconButton, &QPushButton::clicked, this, &MainWindow::onVolumeIconClicked);
    if (m_previousButton) connect(m_previousButton, &QPushButton::clicked, this, &MainWindow::onPreviousClicked);
    if (m_nextButton) connect(m_nextButton, &QPushButton::clicked, this, &MainWindow::onNextClicked);
    if (m_loopButton) connect(m_loopButton, &QPushButton::toggled, this, [this](bool checked) { m_engine->setLoopEnabled(checked); });
    if (m_fullscreenButton) connect(m_fullscreenButton, &QPushButton::clicked, this, &MainWindow::toggleFullscreen);
    if (m_audioTrackButton) connect(m_audioTrackButton, &QPushButton::clicked, this, &MainWindow::openAudioMenu);
    if (m_subtitleTrackButton) connect(m_subtitleTrackButton, &QPushButton::clicked, this, &MainWindow::openSubtitleMenu);
    if (m_aspectRatioButton) connect(m_aspectRatioButton, &QPushButton::clicked, this, &MainWindow::openAspectRatioMenu);
}

void MainWindow::installHoverTrackingRecursive(QWidget* widget)
{
    widget->setMouseTracking(true);
    widget->installEventFilter(this);
    for (QObject* child : widget->children())
        if (QWidget* childWidget = qobject_cast<QWidget*>(child)) installHoverTrackingRecursive(childWidget);
}

void MainWindow::openAudioMenu()
{
    if (!m_audioTrackButton) return;
    GlassMenu menu(this);
    stylePlayerPopupMenu(menu, "Audio track");
    const int current = m_engine->getCurrentAudioStreamIndex();
    for (const auto& track : m_engine->getAudioTracks())
    {
        QAction* action = menu.addAction(audioTrackLabel(track));
        action->setCheckable(true);
        action->setChecked(track.streamIndex == current);
        connect(action, &QAction::triggered, this, [this, track]() { onAudioTrackSelected(track.streamIndex); });
    }
    showControlsMenu(menu, m_audioTrackButton);
}

void MainWindow::openSubtitleMenu()
{
    if (!m_subtitleTrackButton) return;
    GlassMenu menu(this);
    stylePlayerPopupMenu(menu, "Subtitles");
    const int currentSubtitleStreamIndex = m_engine->getCurrentSubtitleStreamIndex();
    const QString externalSubtitlePath =
        QString::fromStdString(m_engine->getExternalSubtitleFilePath());
    const bool hasExternalSubtitle = !externalSubtitlePath.isEmpty();

    QAction* off = menu.addAction("Off");
    off->setCheckable(true);
    off->setChecked(currentSubtitleStreamIndex < 0 && !hasExternalSubtitle);
    connect(off, &QAction::triggered, this, [this]() { onSubtitleTrackSelected(-1); });

    if (hasExternalSubtitle)
    {
        QAction* external = menu.addAction(
            QString("External: %1").arg(QFileInfo(externalSubtitlePath).fileName()));
        external->setCheckable(true);
        external->setChecked(true);
        external->setEnabled(false);
    }

    for (const auto& track : m_engine->getSubtitleTracks())
    {
        QAction* action = menu.addAction(subtitleTrackLabel(track));
        action->setCheckable(true);
        action->setChecked(track.streamIndex == currentSubtitleStreamIndex);
        connect(action, &QAction::triggered, this, [this, track]() { onSubtitleTrackSelected(track.streamIndex); });
    }
    menu.addSeparator();

    auto* timing = new GlassMenu(&menu);
    timing->setTitle(QString("Subtitle timing (%1 s)").arg(m_engine->getSubtitleDelay(), 0, 'f', 1));
    stylePlayerPopupMenu(*timing);
    menu.addMenu(timing);
    QAction* earlier = timing->addAction("Earlier by 0.5 s");
    connect(earlier, &QAction::triggered, this, [this]()
    {
        m_engine->setSubtitleDelay(m_engine->getSubtitleDelay() - 0.5);
    });
    QAction* later = timing->addAction("Later by 0.5 s");
    connect(later, &QAction::triggered, this, [this]()
    {
        m_engine->setSubtitleDelay(m_engine->getSubtitleDelay() + 0.5);
    });
    timing->addSeparator();
    QAction* resetTiming = timing->addAction("Reset timing");
    connect(resetTiming, &QAction::triggered, this, [this]()
    {
        m_engine->setSubtitleDelay(0.0);
    });

    auto addSlider = [&menu](const QString& name, int minimum, int maximum, int value)
    {
        auto* submenu = new GlassMenu(&menu);
        submenu->setTitle(name);
        stylePlayerPopupMenu(*submenu);
        menu.addMenu(submenu);
        auto* row = new QWidget(submenu);
        row->setStyleSheet("background: transparent; color: #e9e9ec;");
        auto* layout = new QVBoxLayout(row);
        layout->setContentsMargins(16, 5, 16, 5);
        layout->setSpacing(3);
        auto* label = new QLabel(name, row);
        auto* slider = new QSlider(Qt::Horizontal, row);
        slider->setRange(minimum, maximum);
        slider->setValue(value);
        slider->setMinimumWidth(190);
        slider->setStyleSheet(
            "QSlider::groove:horizontal { height: 4px; background: #45454d; border-radius: 2px; }"
            "QSlider::sub-page:horizontal { background: #6f9bff; border-radius: 2px; }"
            "QSlider::handle:horizontal { width: 12px; margin: -4px 0; background: #e9e9ec; border-radius: 6px; }");
        layout->addWidget(label);
        layout->addWidget(slider);
        auto* action = new QWidgetAction(submenu);
        action->setDefaultWidget(row);
        submenu->addAction(action);
        return std::make_pair(label, slider);
    };

    auto size = addSlider("Subtitle size", 50, 200,
                          qRound(m_engine->getSubtitleFontScale() * 100));
    auto updateSizeLabel = [label = size.first](int value)
    { label->setText(QString("Subtitle size: %1x").arg(value / 100.0, 0, 'f', 2)); };
    updateSizeLabel(size.second->value());
    connect(size.second, &QSlider::valueChanged, &menu, [this, updateSizeLabel](int value)
    {
        const double scale = value / 100.0;
        updateSizeLabel(value);
        m_engine->setSubtitleFontScale(scale);
        m_settingsScreen->setSubtitleFontScale(scale);
        m_appSettings->setSubtitleFontScale(scale);
    });

    auto position = addSlider("Subtitle position", -50, 50,
                              qRound(m_engine->getSubtitleVerticalOffset() * 100));
    auto updatePositionLabel = [label = position.first](int value)
    { label->setText(QString("Subtitle position: %1% (up)").arg(value)); };
    updatePositionLabel(position.second->value());
    connect(position.second, &QSlider::valueChanged, &menu, [this, updatePositionLabel](int value)
    {
        updatePositionLabel(value);
        m_engine->setSubtitleVerticalOffset(value / 100.0);
    });

    menu.addSeparator();
    QAction* load = menu.addAction("Load Subtitle File...");
    connect(load, &QAction::triggered, this, &MainWindow::onLoadSubtitleFileClicked);
    showControlsMenu(menu, m_subtitleTrackButton);
}

void MainWindow::autoLoadMatchingSubtitle(const QString& mediaFilePath)
{
    const QString subtitlePath = findMatchingSubtitleFile(mediaFilePath);
    if (subtitlePath.isEmpty()) return;

    m_engine->requestLoadSubtitleFile(subtitlePath.toStdString());
    std::cout << "[MainWindow] Auto-loading subtitle: "
              << subtitlePath.toStdString() << std::endl;
}

void MainWindow::openAspectRatioMenu()
{
    if (!m_aspectRatioButton) return;
    GlassMenu menu(this);
    stylePlayerPopupMenu(menu, "Aspect ratio");
    const std::pair<QString, AspectRatioMode> options[] = {
        {"Fit (Default)", AspectRatioMode::Fit}, {"Fill", AspectRatioMode::Fill},
        {"16:9", AspectRatioMode::Ratio_16_9}, {"4:3", AspectRatioMode::Ratio_4_3},
        {"1:1", AspectRatioMode::Ratio_1_1}, {"2.35:1", AspectRatioMode::Ratio_2_35_1}
    };
    for (const auto& option : options)
    {
        QAction* action = menu.addAction(option.first);
        action->setCheckable(true);
        action->setChecked(m_videoWidget->getAspectRatioMode() == option.second);
        connect(action, &QAction::triggered, this, [this, option]() { m_videoWidget->setAspectRatioMode(option.second); });
    }
    showControlsMenu(menu, m_aspectRatioButton);
}

>>>>>>> private/main
void MainWindow::navigateTo(QWidget* screen)
{
    QWidget* current = m_stack->currentWidget();
    if(current && current != screen){
        m_navigationHistory.push_back(current);
    }
    m_stack->setCurrentWidget(screen);
<<<<<<< HEAD
=======
    if (screen == m_playerScreen)
        updateVideoOutputSize();
>>>>>>> private/main
}

void MainWindow::navigateBack(){
    if(m_navigationHistory.empty())
    {
        m_stack->setCurrentWidget(m_homeScreen);
        return;
    }
    QWidget* previous = m_navigationHistory.back();
    m_navigationHistory.pop_back();
    m_stack->setCurrentWidget(previous);
}

void MainWindow::onBackClicked(){
    stopPlayback();
    navigateBack();
    
}

void MainWindow::stopPlayback()
{
<<<<<<< HEAD
=======
    savePlaybackPosition();
    m_seekFeedbackTimer.invalidate();
    m_keyboardSeekTotal = 0;
    setPlaybackCursorHidden(false);
    m_hideControlsTimer->stop();   // a countdown must not leak into the next video
    m_pausedTitleTimer->stop();
    hidePausedTitleOverlay();
    cancelTitleOpenFade();

    m_liveScrubTimer->stop();
    m_userIsSeeking = false;
    m_lastLiveScrubValue = -1;
>>>>>>> private/main
    m_renderTimer->stop();
    m_progressTimer->stop();
    m_audioOutput->stop();
    m_engine->stop();
<<<<<<< HEAD
    m_frameCount = 0;
}

void MainWindow::onVolumeChanged(int value)
{
=======
    m_currentMediaPath.clear();
    m_lastSubtitleStreamIndex = -1;
    m_lastExternalSubtitlePath.clear();
    if (m_qualityBadgeLabel) m_qualityBadgeLabel->hide();
    m_frameCount = 0;
}

void MainWindow::savePlaybackPosition(bool completed)
{
    if (!m_appSettings || !m_appSettings->resumePlayback() ||
        m_currentMediaPath.isEmpty() || !m_engine->isOpen()) return;
    const double position = m_engine->getPosition();
    const double duration = m_engine->getDuration();
    if (completed || (duration > 0 && position >= duration - 5.0))
        m_appSettings->setPlaybackPosition(m_currentMediaPath, 0.0);
    else if (position >= 1.0 && std::isfinite(position))
        m_appSettings->setPlaybackPosition(m_currentMediaPath, position);
}

// The title's effect must render independently from the overlay effect.
void MainWindow::cancelTitleOpenFade()
{
    if (m_titleOpenFade)
    {
        m_titleOpenFade->disconnect(this);
        m_titleOpenFade->stop();
        m_titleOpenFade->deleteLater();
        m_titleOpenFade = nullptr;
    }

    if (m_titleOpenOpacity)
    {
        if (auto* target = qobject_cast<QWidget*>(m_titleOpenOpacity->parent()))
            target->setGraphicsEffect(nullptr);
        m_titleOpenOpacity = nullptr;
    }

    if (m_controlsOverlayOpacity)
        m_controlsOverlayOpacity->setEnabled(true);

    m_titleOpeningFadeActive = false;
    m_titleOpenFadeStarted = false;
}

void MainWindow::fadeInVideoTitleOnOpen()
{
    cancelTitleOpenFade();
    m_hideControlsTimer->stop();

    if (!m_titleLabel) return;

    m_titleOpenOpacity = new QGraphicsOpacityEffect(m_titleLabel);
    m_titleOpenOpacity->setOpacity(0.0);
    m_titleLabel->setGraphicsEffect(m_titleOpenOpacity);

    m_titleOpenFade = new QPropertyAnimation(m_titleOpenOpacity, "opacity", m_titleLabel);
    m_titleOpenFade->setDuration(1700);
    m_titleOpenFade->setEasingCurve(QEasingCurve::OutCubic);
    m_titleOpenFade->setStartValue(0.0);
    m_titleOpenFade->setEndValue(1.0);

    connect(m_titleOpenFade, &QPropertyAnimation::finished, this, [this]()
    {
        cancelTitleOpenFade();
        if (m_stack->currentWidget() == m_playerScreen &&
            m_engine->isPlaying() && !m_engine->isPaused())
        {
            m_hideControlsTimer->start();
        }
    });

    m_titleOpeningFadeActive = true;
    m_controlsOverlayShouldHide = false;
    if (m_controlsOverlayFade) m_controlsOverlayFade->stop();
    if (m_controlsOverlayOpacity)
    {
        m_controlsOverlayOpacity->setOpacity(1.0);
        m_controlsOverlayOpacity->setEnabled(false);
    }
    if (m_controlsOverlay) m_controlsOverlay->show();
}

void MainWindow::startVideoTitleFade()
{
    if (!m_titleOpenFade || m_titleOpenFadeStarted) return;

    m_titleOpenFadeStarted = true;
    m_titleOpenFade->start();
}

void MainWindow::onVolumeChanged(int value)
{
    m_currentVolumeValue = value;
>>>>>>> private/main
    const float breakpoint = 0.8f;
    const float maxVolume  = 4.0f;

    float p = value / 400.0f;
    float volume;

    if (p <= breakpoint)
    {
        volume = p / breakpoint;
    }
    else
    {
        volume = 1.0f + (p - breakpoint) / (1.0f - breakpoint)
                       * (maxVolume - 1.0f);
    }

    m_audioOutput->setVolume(volume);
    m_volumeSlider->setTickPosition(QSlider::TicksBelow);
    m_volumeSlider->setTickInterval(400);

<<<<<<< HEAD
    m_volumeIconButton->setIcon(QIcon(iconPath(m_appSettings->getDefaultVolume() > 0 ? "volume.svg" : "volume-mute.svg")));

    if (value > 0)
    {
        m_lastNonZeroVolume = value;
        m_volumeIconButton->setIcon(QIcon(iconPath("volume.svg")));
    }
    else
    {
        m_volumeIconButton->setIcon(QIcon(iconPath("volume-mute.svg")));
    }
=======
    if (value > 0)
    {
        m_lastNonZeroVolume = value;
    }
    updateVolumeIcon(value);
}

void MainWindow::updateVolumeIcon(int value)
{
    if (!m_volumeIconButton) return;
    const QString iconName = volumeIconFileFor(value);

    // The supplied artwork has a 24x24 view box. A 20 px icon gives it a
    // consistent optical size in the 36 px button without clipping its waves.
    m_volumeIconButton->setIconSize(QSize(20, 20));

    if (iconName == m_displayedVolumeIconName &&
        iconName == m_pendingVolumeIconName)
        return;

    // A newly created/rebuilt theme button needs an icon immediately. Later
    // state changes use a short eased squash-and-pop motion instead of a fade.
    if (m_displayedVolumeIconName.isEmpty())
    {
        m_volumeIconButton->setIcon(QIcon(iconPath(iconName)));
        m_displayedVolumeIconName = iconName;
        m_pendingVolumeIconName = iconName;
        return;
    }

    m_pendingVolumeIconName = iconName;
    if (!m_volumeIconTransition)
    {
        m_volumeIconTransition = new QVariantAnimation(this);
        m_volumeIconTransition->setDuration(190);
        m_volumeIconTransition->setEasingCurve(QEasingCurve::OutCubic);
        connect(m_volumeIconTransition, &QVariantAnimation::valueChanged,
                this, [this](const QVariant& iconSize)
        {
            if (!m_volumeIconButton) return;
            if (m_volumeIconTransition->currentTime() >=
                    m_volumeIconTransition->duration() / 2 &&
                m_displayedVolumeIconName != m_pendingVolumeIconName)
            {
                m_volumeIconButton->setIcon(
                    QIcon(iconPath(m_pendingVolumeIconName)));
                m_displayedVolumeIconName = m_pendingVolumeIconName;
            }
            m_volumeIconButton->setIconSize(iconSize.toSize());
        });
    }

    m_volumeIconTransition->stop();
    m_volumeIconTransition->setStartValue(QSize(20, 20));
    m_volumeIconTransition->setKeyValueAt(0.42, QSize(15, 15));
    m_volumeIconTransition->setKeyValueAt(0.62, QSize(22, 22));
    m_volumeIconTransition->setEndValue(QSize(20, 20));
    m_volumeIconTransition->start();
}

void MainWindow::animateButtonIcon(QPushButton* button, bool pressed)
{
    // Play/pause owns its full state-change animation. Letting this generic
    // press animation run too makes both animations fight over iconSize.
    if (!button || !button->isEnabled() || button == m_volumeIconButton ||
        button == m_playPauseButton)
        return;

    const QSize currentSize = button->iconSize();
    QSize baseSize = button->property("sumPlayerBaseIconSize").toSize();
    if (!baseSize.isValid())
    {
        baseSize = currentSize;
        button->setProperty("sumPlayerBaseIconSize", baseSize);
    }

    QVariantAnimation* animation = button->findChild<QVariantAnimation*>(
        "sumPlayerIconPressAnimation");
    if (!animation)
    {
        animation = new QVariantAnimation(button);
        animation->setObjectName("sumPlayerIconPressAnimation");
        connect(animation, &QVariantAnimation::valueChanged, button,
                [button](const QVariant& iconSize)
        {
            button->setIconSize(iconSize.toSize());
        });
    }

    animation->stop();
    animation->setStartValue(currentSize);
    if (pressed)
    {
        animation->setDuration(75);
        animation->setEasingCurve(QEasingCurve::InCubic);
        animation->setEndValue(QSize(
            std::max(10, baseSize.width() - 3),
            std::max(10, baseSize.height() - 3)));
    }
    else
    {
        animation->setDuration(150);
        animation->setEasingCurve(QEasingCurve::OutBack);
        animation->setKeyValueAt(0.55,
            QSize(baseSize.width() + 2, baseSize.height() + 2));
        animation->setEndValue(baseSize);
    }
    animation->start();
}

void MainWindow::transitionPlayPauseIcon(const QString& iconName)
{
    if (!m_playPauseButton) return;

    if (auto* running = m_playPauseButton->findChild<QSequentialAnimationGroup*>(
            "sumPlayerPlayPauseTransition"))
    {
        running->stop();
        running->deleteLater();
    }

    auto* sequence = new QSequentialAnimationGroup(m_playPauseButton);
    sequence->setObjectName("sumPlayerPlayPauseTransition");
    auto* shrink = new QVariantAnimation(sequence);
    shrink->setDuration(115);
    shrink->setEasingCurve(QEasingCurve::InCubic);
    shrink->setStartValue(m_playPauseButton->iconSize());
    shrink->setEndValue(QSize(13, 13));
    connect(shrink, &QVariantAnimation::valueChanged, m_playPauseButton,
            [button = m_playPauseButton](const QVariant& size)
    {
        button->setIconSize(size.toSize());
    });

    auto* expand = new QVariantAnimation(sequence);
    expand->setDuration(185);
    expand->setEasingCurve(QEasingCurve::OutBack);
    expand->setStartValue(QSize(13, 13));
    expand->setEndValue(QSize(20, 20));
    connect(expand, &QVariantAnimation::valueChanged, m_playPauseButton,
            [button = m_playPauseButton](const QVariant& size)
    {
        button->setIconSize(size.toSize());
    });

    connect(shrink, &QVariantAnimation::finished, m_playPauseButton,
            [button = m_playPauseButton, iconName]()
    {
        button->setIcon(QIcon(iconPath(iconName)));
    });
    connect(sequence, &QSequentialAnimationGroup::finished, m_playPauseButton,
            [button = m_playPauseButton]()
    {
        button->setIconSize(QSize(20, 20));
    });

    sequence->addAnimation(shrink);
    sequence->addAnimation(expand);
    sequence->start(QAbstractAnimation::DeleteWhenStopped);
>>>>>>> private/main
}

void MainWindow::onVolumeIconClicked()
{
    if (m_volumeSlider->value() > 0)
    {
        m_lastNonZeroVolume = m_volumeSlider->value();
        m_volumeSlider->setValue(0);
    }
    else
    {
        m_volumeSlider->setValue(m_lastNonZeroVolume);
    }
}

<<<<<<< HEAD
=======
// Shared "start a session" path for single files and playlist items.
// Callers stop the previous session first (stopPlayback()).
bool MainWindow::beginPlayback(const QString& filePath, const QString& title)
{
    if (!m_engine->open(filePath.toStdString()))
    {
        m_metadataLabel->setText("Failed to open file.");
        return false;
    }

    m_currentMediaPath = QFileInfo(filePath).absoluteFilePath();
    m_lastPositionSaveMs = QDateTime::currentMSecsSinceEpoch();
    m_appSettings->setLastVideo(m_currentMediaPath);
    const double resumeAt = m_appSettings->resumePlayback()
        ? m_appSettings->playbackPosition(m_currentMediaPath) : 0.0;

    m_engine->setSubtitleFontScale(m_appSettings->getSubtitleFontScale());
    autoLoadMatchingSubtitle(filePath);

    updateMetadataDisplay(filePath);
    m_currentTitleText = title;
    if (m_titleLabel) m_titleLabel->setText(m_currentTitleText);
    if (m_pausedTitleOverlay) m_pausedTitleOverlay->setText(m_currentTitleText);

    fadeInVideoTitleOnOpen();
    navigateTo(m_playerScreen);

    m_engine->setVideoFrameCallback(
        [this](std::vector<uint8_t>&& data, int w, int h, int ls,
               double aspect, double rotation)
        {
            m_videoWidget->displayFrame(std::move(data), w, h, ls, aspect, rotation);
            startVideoTitleFade();
        }
    );

    m_audioOutput->start(44100, 2, m_engine->getAudioQueue(), m_engine->getAVSync());
    m_engine->play();
    if (resumeAt >= 1.0 && m_engine->getDuration() > 0.0 &&
        resumeAt < m_engine->getDuration() - 5.0)
        m_engine->requestSeek(resumeAt);
    showPlaybackFeedback(true);
    if (m_engine->getHeight() <= 0)
        startVideoTitleFade();
    m_frameCount = 0;
    m_renderTimer->start();
    m_progressTimer->start();
    if (m_playPauseButton)
    {
        m_playPauseButton->setEnabled(true);
        m_playPauseButton->setIcon(QIcon(iconPath("pause.svg")));
    }

    return true;
}

>>>>>>> private/main
void MainWindow::onOpenFileClicked()
{
    stopPlayback(); 

    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Open Media File",
        QString(),
<<<<<<< HEAD
        "Media Files (*.mp4 *.mkv *.avi *.mov *.mp3 *.flac *.wav)"
        ";;All Files (*.*)"
=======
        mediaFileDialogFilter()
>>>>>>> private/main
    );

    if (filePath.isEmpty())
        return;

<<<<<<< HEAD
    std::string path = filePath.toStdString();

    if (!m_engine->open(path))
    {
        m_metadataLabel->setText("Failed to open file.");
        return;
    }

    m_engine->setSubtitleFontScale(m_appSettings->getSubtitleFontScale());

    m_currentPlaylistIndex = -1;
    m_currentItemIndex = -1;
    m_nextButton->setEnabled(false);
    m_previousButton->setEnabled(false);

    navigateTo(m_playerScreen);

    m_engine->setVideoFrameCallback(
        [this](const uint8_t* data, int w, int h, int ls)
        {
            m_videoWidget->displayFrame(data, w, h, ls);
        }
    );

    updateMetadataDisplay(filePath);
    m_titleLabel->setText(QFileInfo(filePath).fileName());

    m_audioOutput->start(
        44100, 2,
        m_engine->getAudioQueue(),
        m_engine->getAVSync()
    );

    m_engine->play();
    m_frameCount = 0;
    m_renderTimer->start();
    m_progressTimer->start();
    m_playPauseButton->setEnabled(true);
    m_playPauseButton->setIcon(QIcon(iconPath("pause.svg")));
=======
    if (!beginPlayback(filePath, QFileInfo(filePath).fileName()))
        return;

    m_currentPlaylistIndex = -1;
    m_currentItemIndex = -1;
    if (m_nextButton) m_nextButton->setEnabled(false);
    if (m_previousButton) m_previousButton->setEnabled(false);

>>>>>>> private/main
    std::cout << "[MainWindow] Playback started." << std::endl;
}

void MainWindow::onPlaylistOpenRequested(int playlistIndex)
{
    m_playlistDetailScreen->showPlaylist(playlistIndex);
    navigateTo(m_playlistDetailScreen);
}

void MainWindow::onPlaylistItemPlayRequested(int itemIndex, const QString& filepath)
{
    int playlistIndex = m_playlistDetailScreen->getCurrentPlaylistIndex();
    playFromPlaylist(playlistIndex, itemIndex);
}

void MainWindow::playFromPlaylist(int playlistIndex, int itemIndex)
{
    Playlist* pl = m_playlistManager->getPlaylist(playlistIndex);
    if (!pl) return;

    const PlaylistItem* item = pl->getItem(itemIndex);
    if (!item) return;

    m_currentPlaylistIndex = playlistIndex;
    m_currentItemIndex = itemIndex;

<<<<<<< HEAD
    QString filepath = QString::fromStdString(item->filepath);

    stopPlayback();
    std::string path = filepath.toStdString();

    if (!m_engine->open(path))
    {
        m_metadataLabel->setText("Failed to open the file.");
        return;
    }

    m_engine->setSubtitleFontScale(m_appSettings->getSubtitleFontScale());

    navigateTo(m_playerScreen);

    m_engine->setVideoFrameCallback(
        [this](const uint8_t* data, int w, int h, int ls)
        {
            m_videoWidget->displayFrame(data, w, h, ls);
        }
    );

    updateMetadataDisplay(filepath);
    m_titleLabel->setText(QFileInfo(filepath).fileName());

    m_audioOutput->start(44100, 2, m_engine->getAudioQueue(), m_engine->getAVSync());
    m_engine->play();
    m_frameCount = 0;
    m_renderTimer->start();
    m_progressTimer->start();
    m_playPauseButton->setEnabled(true);
    m_playPauseButton->setIcon(QIcon(iconPath("pause.svg")));

    m_nextButton->setEnabled(pl->getItem(itemIndex + 1) != nullptr);
    m_previousButton->setEnabled(itemIndex > 0);
=======
    stopPlayback();

    if (!beginPlayback(QString::fromStdString(item->filepath),
                       QString::fromStdString(item->displayName)))
        return;

    if (m_nextButton) m_nextButton->setEnabled(pl->getItem(itemIndex + 1) != nullptr);
    if (m_previousButton) m_previousButton->setEnabled(itemIndex > 0);
>>>>>>> private/main
}

void MainWindow::onNextClicked()
{
    if (m_currentPlaylistIndex < 0) return;
    playFromPlaylist(m_currentPlaylistIndex, m_currentItemIndex + 1);
}

void MainWindow::onPreviousClicked()
{
    if (m_currentPlaylistIndex < 0) return;
    if (m_currentItemIndex <= 0) return;
    playFromPlaylist(m_currentPlaylistIndex, m_currentItemIndex - 1);
}

<<<<<<< HEAD
void MainWindow::showControlsOverlay()
{
    m_controlsOverlay->show();
    m_hideControlsTimer->start();
=======
void MainWindow::showControlsOverlay(bool restartHideTimer)
{
    if (!m_controlsOverlay || !m_controlsOverlayOpacity || !m_controlsOverlayFade)
        return;

    m_controlsOverlayShouldHide = false;
    setPlaybackCursorHidden(false);
    m_controlsOverlay->raise();
    if (!m_controlsOverlay->isVisible())
    {
        m_controlsOverlayOpacity->setOpacity(0.0);
        m_controlsOverlay->show();
    }

    m_controlsOverlayFade->stop();
    m_controlsOverlayFade->setDuration(260);
    m_controlsOverlayFade->setEasingCurve(QEasingCurve::OutCubic);
    m_controlsOverlayFade->setStartValue(m_controlsOverlayOpacity->opacity());
    m_controlsOverlayFade->setEndValue(1.0);
    m_controlsOverlayFade->start();
    if (restartHideTimer && !m_titleOpeningFadeActive && !m_controlsMenuOpen)
    {
        if (m_engine->isPaused())
            m_hideControlsTimer->stop();
        else
            m_hideControlsTimer->start();
    }
}

void MainWindow::showControlsMenu(QMenu& menu, QPushButton* anchor)
{
    m_controlsMenuOpen = true;
    m_hideControlsTimer->stop();
    showControlsOverlay(false);
    showPlayerPopup(menu, anchor);
    m_controlsMenuOpen = false;
    if (m_stack->currentWidget() == m_playerScreen && m_engine->isPlaying() &&
        !m_engine->isPaused() && !m_titleOpeningFadeActive)
        m_hideControlsTimer->start();
}

void MainWindow::setPlaybackCursorHidden(bool hidden)
{
    if (m_playbackCursorHidden == hidden) return;

    if (hidden)
    {
        QApplication::setOverrideCursor(Qt::BlankCursor);
        m_playbackCursorHidden = true;
    }
    else
    {
        QApplication::restoreOverrideCursor();
        m_playbackCursorHidden = false;
    }
>>>>>>> private/main
}

void MainWindow::hideControlsOverlay()
{
<<<<<<< HEAD
    if (m_stack->currentWidget() == m_playerScreen && m_engine->isPlaying() && !m_engine->isPaused())
    {
        m_controlsOverlay->hide();
=======
    if (m_controlsMenuOpen) return;
    if (m_stack->currentWidget() == m_playerScreen &&
        (m_engine->isPlaying() || m_engine->isPaused()) &&
        m_controlsOverlay && m_controlsOverlayOpacity &&
        m_controlsOverlayFade)
    {
        m_controlsOverlayShouldHide = true;
        m_controlsOverlayFade->stop();
        m_controlsOverlayFade->setDuration(800);
        m_controlsOverlayFade->setEasingCurve(QEasingCurve::InOutCubic);
        m_controlsOverlayFade->setStartValue(m_controlsOverlayOpacity->opacity());
        m_controlsOverlayFade->setEndValue(0.0);
        m_controlsOverlayFade->start();
>>>>>>> private/main
    }
}

void MainWindow::onLoadSubtitleFileClicked()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Load Subtitle File",
        QString(),
        "Subtitle Files (*.srt *.ass *.ssa *.vtt);;All Files (*.*)"
    );

    if (filePath.isEmpty())
        return;

    m_engine->requestLoadSubtitleFile(filePath.toStdString());
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
<<<<<<< HEAD
=======
    if (event->type() == QEvent::KeyPress &&
        m_stack->currentWidget() == m_playerScreen &&
        handleKeyboardShortcut(static_cast<QKeyEvent*>(event)))
    {
        return true;
    }

    if (watched == m_videoWidget && event->type() == QEvent::Resize)
    {
        updateVideoOutputSize();
        updateFeedbackPosition();
    }

>>>>>>> private/main
    if (event->type() == QEvent::MouseMove)
    {
        if (m_stack->currentWidget() == m_playerScreen)
        {
<<<<<<< HEAD
            showControlsOverlay();
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

=======
            hidePausedTitleOverlay();
            if (m_engine->isPaused())
                m_pausedTitleTimer->start();
            showControlsOverlay();
        }
    }

    if (QPushButton* button = qobject_cast<QPushButton*>(watched))
    {
        const bool isDeclarativeButton = m_declarativeRoot &&
            (button == m_declarativeRoot || m_declarativeRoot->isAncestorOf(button));
        if (isDeclarativeButton && event->type() == QEvent::MouseButtonPress)
            animateButtonIcon(button, true);
        else if (isDeclarativeButton && event->type() == QEvent::MouseButtonRelease)
            animateButtonIcon(button, false);
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::installKeyboardShortcutFilterRecursive(QWidget* widget)
{
    if (!widget) return;
    widget->installEventFilter(this);
    for (QObject* child : widget->children())
    {
        if (QWidget* childWidget = qobject_cast<QWidget*>(child))
            installKeyboardShortcutFilterRecursive(childWidget);
    }
}

void MainWindow::updateVideoOutputSize()
{
    if (!m_engine || !m_videoWidget) return;
    const qreal dpr = m_videoWidget->devicePixelRatioF();
    const int targetWidth = std::max(1, (int)std::lround(m_videoWidget->width() * dpr));
    const int targetHeight = std::max(1, (int)std::lround(m_videoWidget->height() * dpr));
    m_engine->setVideoOutputSize(targetWidth, targetHeight);
}

>>>>>>> private/main
void MainWindow::onAudioTrackSelected(int streamIndex)
{
    std::cout << "[Timing] Audio switch requested at "
               << std::chrono::steady_clock::now().time_since_epoch().count() << std::endl;
    m_engine->requestAudioTrackChange(streamIndex);
}

void MainWindow::onSubtitleTrackSelected(int streamIndex)
{
<<<<<<< HEAD
    m_engine->requestSubtitleTrackChange(streamIndex);
}

=======
    const std::string externalPath = m_engine->getExternalSubtitleFilePath();
    if (!externalPath.empty())
        m_lastExternalSubtitlePath = QString::fromStdString(externalPath);

    const int currentStreamIndex = m_engine->getCurrentSubtitleStreamIndex();
    if (currentStreamIndex >= 0)
        m_lastSubtitleStreamIndex = currentStreamIndex;
    if (streamIndex >= 0)
        m_lastSubtitleStreamIndex = streamIndex;

    m_engine->requestSubtitleTrackChange(streamIndex);
}

void MainWindow::cycleAudioTrack()
{
    const auto tracks = m_engine->getAudioTracks();
    if (tracks.empty()) return;

    const int currentStreamIndex = m_engine->getCurrentAudioStreamIndex();
    size_t currentPosition = tracks.size();
    for (size_t i = 0; i < tracks.size(); ++i)
    {
        if (tracks[i].streamIndex == currentStreamIndex)
        {
            currentPosition = i;
            break;
        }
    }

    const size_t nextPosition =
        currentPosition == tracks.size() ? 0 : (currentPosition + 1) % tracks.size();
    m_engine->requestAudioTrackChange(tracks[nextPosition].streamIndex);
}

void MainWindow::cycleSubtitleTrack(bool reverse)
{
    const auto tracks = m_engine->getSubtitleTracks();
    const int currentStreamIndex = m_engine->getCurrentSubtitleStreamIndex();
    const QString externalPath =
        QString::fromStdString(m_engine->getExternalSubtitleFilePath());
    if (!externalPath.isEmpty())
        m_lastExternalSubtitlePath = externalPath;

    int currentPosition = -1;
    for (size_t i = 0; i < tracks.size(); ++i)
    {
        if (tracks[i].streamIndex == currentStreamIndex)
        {
            currentPosition = static_cast<int>(i);
            break;
        }
    }

    const bool externalActive = currentStreamIndex < 0 && !externalPath.isEmpty();
    if (tracks.empty())
    {
        if (externalActive)
            onSubtitleTrackSelected(-1);
        else if (!m_lastExternalSubtitlePath.isEmpty())
            m_engine->requestLoadSubtitleFile(m_lastExternalSubtitlePath.toStdString());
        else
            openSubtitleMenu();
        return;
    }

    if (externalActive)
    {
        if (reverse)
            onSubtitleTrackSelected(tracks.back().streamIndex);
        else
            onSubtitleTrackSelected(tracks.front().streamIndex);
        return;
    }

    if (currentPosition < 0)
    {
        if (reverse)
            onSubtitleTrackSelected(tracks.back().streamIndex);
        else
            onSubtitleTrackSelected(tracks.front().streamIndex);
        return;
    }

    const int nextPosition = currentPosition + (reverse ? -1 : 1);
    if (nextPosition >= 0 && nextPosition < static_cast<int>(tracks.size()))
    {
        onSubtitleTrackSelected(tracks[static_cast<size_t>(nextPosition)].streamIndex);
    }
    else if (!reverse && !m_lastExternalSubtitlePath.isEmpty())
    {
        m_engine->requestLoadSubtitleFile(m_lastExternalSubtitlePath.toStdString());
    }
    else
    {
        onSubtitleTrackSelected(-1);
    }
}

void MainWindow::toggleSubtitles()
{
    const int currentStreamIndex = m_engine->getCurrentSubtitleStreamIndex();
    const QString externalPath =
        QString::fromStdString(m_engine->getExternalSubtitleFilePath());
    const auto tracks = m_engine->getSubtitleTracks();

    if (currentStreamIndex >= 0 || !externalPath.isEmpty())
    {
        onSubtitleTrackSelected(-1);
        return;
    }

    if (m_lastSubtitleStreamIndex >= 0)
    {
        for (const auto& track : tracks)
        {
            if (track.streamIndex == m_lastSubtitleStreamIndex)
            {
                onSubtitleTrackSelected(track.streamIndex);
                return;
            }
        }
    }

    if (!m_lastExternalSubtitlePath.isEmpty())
    {
        m_engine->requestLoadSubtitleFile(m_lastExternalSubtitlePath.toStdString());
        return;
    }

    if (!tracks.empty())
        onSubtitleTrackSelected(tracks.front().streamIndex);
    else
        openSubtitleMenu();
}

void MainWindow::cycleAspectRatio()
{
    const AspectRatioMode modes[] = {
        AspectRatioMode::Fit,
        AspectRatioMode::Fill,
        AspectRatioMode::Ratio_16_9,
        AspectRatioMode::Ratio_4_3,
        AspectRatioMode::Ratio_1_1,
        AspectRatioMode::Ratio_2_35_1
    };

    int currentPosition = 0;
    for (int i = 0; i < static_cast<int>(sizeof(modes) / sizeof(modes[0])); ++i)
    {
        if (m_videoWidget->getAspectRatioMode() == modes[i])
        {
            currentPosition = i;
            break;
        }
    }
    const int nextPosition =
        (currentPosition + 1) % static_cast<int>(sizeof(modes) / sizeof(modes[0]));
    m_videoWidget->setAspectRatioMode(modes[nextPosition]);
}

>>>>>>> private/main
void MainWindow::onHomeOpenFileRequested()
{
    onOpenFileClicked();  
}

void MainWindow::onPlayPauseClicked()
{
    if (!m_engine->isPlaying() && !m_engine->isPaused())
    {
        return;
    }

    if(m_engine->isPaused())
    {
        m_engine->resume();
        m_audioOutput->resume();
<<<<<<< HEAD
        m_playPauseButton->setIcon(QIcon(iconPath("pause.svg")));
=======
        m_pausedTitleTimer->stop();
        hidePausedTitleOverlay();
        transitionPlayPauseIcon("pause.svg");
        showPlaybackFeedback(true);
>>>>>>> private/main
        std::cout<<"[MainWindow] resumed."<<std::endl;
    }
    else
    {
        m_engine->pause();
        m_audioOutput->pause();
<<<<<<< HEAD
        m_playPauseButton->setIcon(QIcon(iconPath("play.svg")));
=======
        m_hideControlsTimer->stop();
        m_pausedTitleTimer->start();
        transitionPlayPauseIcon("play.svg");
        showPlaybackFeedback(false);
>>>>>>> private/main
        std::cout<<"[MainWindow] paused. " <<std::endl;
    }
}

<<<<<<< HEAD
void MainWindow::onSeekSliderPressed()
{
    m_userIsSeeking = true;
=======
void MainWindow::updateFeedbackPosition()
{
    if (!m_videoWidget || !m_playerScreen || !m_playbackFeedbackLabel) return;
    QRect videoRect = m_videoWidget->visibleVideoRect();
    videoRect.translate(m_videoWidget->mapTo(m_playerScreen, QPoint(0, 0)));
    const int labelWidth = m_playbackFeedbackLabel->width();
    const int labelHeight = m_playbackFeedbackLabel->height();
    const double rightMargin = m_feedbackIsVolume ? 0.049 : 0.05;
    const double verticalPosition = m_feedbackIsVolume ? 0.81 : 0.84;
    int x = videoRect.right() + 1 - labelWidth - qRound(videoRect.width() * rightMargin);
    int y = videoRect.top() + qRound(videoRect.height() * verticalPosition);
    x = qBound(8, x, qMax(8, m_playerScreen->width() - labelWidth - 8));
    y = qBound(8, y, qMax(8, m_playerScreen->height() - labelHeight - 8));
    m_playbackFeedbackLabel->move(x, y);
}

void MainWindow::showPlaybackFeedback(bool playing)
{
    if (!m_playbackFeedbackLabel || !m_playbackFeedbackOpacity ||
        !m_playbackFeedbackAnimation || !m_playerScreen)
        return;

    if (m_feedbackIconScaleAnimation) m_feedbackIconScaleAnimation->stop();
    m_volumeFeedbackPercent->hide();
    m_playbackFeedbackLabel->setFixedSize(48, 64);
    m_playbackFeedbackLabel->setAlignment(Qt::AlignCenter);
    const QString iconName = playing ? "pause.svg" : "play.svg";
    const QPixmap icon = QIcon(iconPath(iconName)).pixmap(QSize(52, 58));
    m_playbackFeedbackLabel->setPixmap(icon);

    m_feedbackIsVolume = false;
    updateFeedbackPosition();
    m_playbackFeedbackLabel->raise();
    m_playbackFeedbackLabel->show();

    m_playbackFeedbackAnimation->stop();
    if (!playing)
    {
        m_playbackFeedbackOpacity->setOpacity(1.0);
        return;
    }

    m_playbackFeedbackOpacity->setOpacity(0.0);
    m_playbackFeedbackAnimation->start();
}

void MainWindow::showSeekFeedback(int seconds)
{
    if (!m_playbackFeedbackLabel || !m_playbackFeedbackOpacity || !m_playbackFeedbackAnimation)
        return;
    if (m_feedbackIconScaleAnimation) m_feedbackIconScaleAnimation->stop();
    m_volumeFeedbackPercent->hide();
    m_playbackFeedbackLabel->setFixedSize(80, 64);
    m_playbackFeedbackLabel->setAlignment(Qt::AlignCenter);
    m_playbackFeedbackLabel->setStyleSheet(
        "QLabel { color: rgba(202,199,199,219); background: transparent;"
        " border: none; font-size: 20px; font-weight: 600; }");
    m_playbackFeedbackLabel->setText(QString("%1%2s")
        .arg(seconds > 0 ? "+" : "").arg(seconds));
    m_feedbackIsVolume = false;
    updateFeedbackPosition();
    m_playbackFeedbackLabel->raise();
    m_playbackFeedbackLabel->show();
    m_playbackFeedbackAnimation->stop();
    m_playbackFeedbackOpacity->setOpacity(0.0);
    m_playbackFeedbackAnimation->start();
}

void MainWindow::showPausedTitleOverlay()
{
    if (!m_pausedTitleOverlay || !m_videoWidget || !m_playerScreen ||
        m_stack->currentWidget() != m_playerScreen || !m_engine->isPaused())
        return;

    m_pausedTitleOverlay->setText(m_currentTitleText);
    m_hideControlsTimer->stop();
    if (m_playbackFeedbackAnimation) m_playbackFeedbackAnimation->stop();
    if (m_playbackFeedbackLabel) m_playbackFeedbackLabel->hide();

    hideControlsOverlay();
    m_pausedTitleOverlay->setGeometry(m_playerScreen->rect());
    m_pausedTitleOverlay->raise();
    m_pausedTitleOverlay->show();
}

void MainWindow::hidePausedTitleOverlay()
{
    if (m_pausedTitleOverlay)
        m_pausedTitleOverlay->hide();
}

void MainWindow::showVolumeFeedback(int volume)
{
    if (!m_playbackFeedbackLabel || !m_playbackFeedbackOpacity ||
        !m_playbackFeedbackAnimation || !m_playerScreen)
        return;

    m_playbackFeedbackLabel->setFixedSize(64, 84);
    m_playbackFeedbackLabel->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
    m_volumeFeedbackPercent->setGeometry(0, 0, 64, 22);
    m_volumeFeedbackPercent->setText(QString::number(qBound(0, volume, 400) / 2) + "%");
    m_volumeFeedbackPercent->show();
    const QString iconName = volumeIconFileFor(volume);
    const QIcon icon(iconPath(iconName));
    m_feedbackVolumeIconName = iconName;
    const QSize finalSize(52, 58);
    m_playbackFeedbackLabel->setPixmap(icon.pixmap(QSize(50, 44)));

    m_feedbackIsVolume = true;
    updateFeedbackPosition();
    m_playbackFeedbackLabel->raise();
    m_playbackFeedbackLabel->show();

    if (!m_feedbackIconScaleAnimation)
    {
        m_feedbackIconScaleAnimation = new QVariantAnimation(this);
        m_feedbackIconScaleAnimation->setDuration(190);
        m_feedbackIconScaleAnimation->setEasingCurve(QEasingCurve::OutCubic);
        connect(m_feedbackIconScaleAnimation, &QVariantAnimation::valueChanged,
                this, [this](const QVariant& iconSize)
        {
            if (m_playbackFeedbackLabel)
            {
                const QIcon currentIcon(
                    iconPath(m_feedbackVolumeIconName));
                m_playbackFeedbackLabel->setPixmap(
                    currentIcon.pixmap(iconSize.toSize()));
            }
        });
    }

    m_feedbackIconScaleAnimation->stop();
    m_feedbackIconScaleAnimation->setStartValue(QSize(40, 44));
    m_feedbackIconScaleAnimation->setKeyValueAt(0.42, QSize(34, 38));
    m_feedbackIconScaleAnimation->setKeyValueAt(0.62, QSize(56, 62));
    m_feedbackIconScaleAnimation->setEndValue(finalSize);
    m_feedbackIconScaleAnimation->start();

    m_playbackFeedbackAnimation->stop();
    m_playbackFeedbackOpacity->setOpacity(0.0);
    m_playbackFeedbackAnimation->start();
}

void MainWindow::onSeekSliderPressed()
{
    if (!m_engine->isOpen()) return;
    m_userIsSeeking = true;
    m_lastLiveScrubValue = -1;
    m_liveScrubTimer->start();
>>>>>>> private/main
}

void MainWindow::onSeekSliderReleased()
{
<<<<<<< HEAD
    if(!m_engine->isOpen()) { m_userIsSeeking = false; return; }
    
    int sliderValue = m_progressSlider->value();
    double fraction = sliderValue / 1000.0;
    double duration = m_engine->getDuration();
    double target = fraction * duration;

    m_engine->requestSeek(target);

    m_userIsSeeking = false;

    std::cout << "[MainWindow] Seek slider released. Target sec "<< target << "s" <<std::endl;
=======
    m_liveScrubTimer->stop();
    if(!m_engine->isOpen())
    {
        m_userIsSeeking = false;
        return;
    }
    
    int sliderValue = m_progressSlider->value();
    double fraction = double(sliderValue - m_progressSlider->minimum()) /
        qMax(1, m_progressSlider->maximum() - m_progressSlider->minimum());
    fraction = qBound(0.0, fraction, 1.0);
    double duration = m_engine->getDuration();
    double target = fraction * duration;

    // Always submit the final target. The engine coalesces any earlier
    // throttled scrub target until its current A/V reset has recovered.
    m_engine->requestSeek(target);

    m_userIsSeeking = false;
    m_lastLiveScrubValue = -1;

    std::cout << "[MainWindow] Seek committed at " << target << "s" << std::endl;
}

void MainWindow::onLiveScrubTick()
{
    if (!m_userIsSeeking || !m_engine->isOpen())
    {
        m_liveScrubTimer->stop();
        return;
    }

    const int sliderValue = m_progressSlider->value();
    if (sliderValue == m_lastLiveScrubValue) return;
    m_lastLiveScrubValue = sliderValue;

    const int range = m_progressSlider->maximum() - m_progressSlider->minimum();
    const double duration = m_engine->getDuration();
    if (range <= 0 || duration <= 0.0) return;
    const double fraction = qBound(0.0,
        double(sliderValue - m_progressSlider->minimum()) / range, 1.0);
    m_engine->requestSeek(fraction * duration);
>>>>>>> private/main
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
<<<<<<< HEAD
    if(event->key() == Qt::Key_S && m_engine->isOpen())
    {
        double mid = m_engine->getDuration() / 2.0;
        m_engine->requestSeek(mid);
        std::cout<<"[MainWindow] seek to middle: " <<mid<<std::endl;
    }

    if(event->key() == Qt::Key_Space && m_engine->isOpen())
    {
        onPlayPauseClicked();

    }
    if(event->key() == Qt::Key_P && m_engine->isOpen())
    {
        onPlayPauseClicked();

    }
    if(event->key() == Qt::Key_Right && m_engine->isOpen())
    {
        double forward = m_engine->getPosition() + 10.0;
        if(forward > m_engine->getDuration()) forward = m_engine->getDuration();
        m_engine->requestSeek(forward);
        std::cout<<"[MainWindow] seek forward 10s to: " <<forward<<std::endl;
    }

    if(event->key() == Qt::Key_Left && m_engine->isOpen())
    {
        double backward = m_engine->getPosition() - 10.0;
        if(backward < 0.0) backward = 0.0;
        m_engine->requestSeek(backward);
        std::cout<<"[MainWindow] seek backward 10s to: " <<backward<<std::endl;
    }

    if(event->key() == Qt::Key_L && m_engine->isOpen())
    {
        double forward = m_engine->getPosition() + 10.0;
        if(forward > m_engine->getDuration()) forward = m_engine->getDuration();
        m_engine->requestSeek(forward);
        std::cout<<"[MainWindow] seek forward 10s to: " <<forward<<std::endl;
    }

    if(event->key() == Qt::Key_K && m_engine->isOpen())
    {
        double backward = m_engine->getPosition() - 10.0;
        if(backward < 0.0) backward = 0.0;
        m_engine->requestSeek(backward);
        std::cout<<"[MainWindow] seek backward 10s to: " <<backward<<std::endl;
    }


    if(m_engine->isOpen() && (event->key() >= Qt::Key_0 && event->key() <= Qt::Key_5))
        {
            auto tracks = m_engine->getAudioTracks();
            int requestedPosition = event->key() - Qt::Key_0;

            if (requestedPosition >= (int)tracks.size())
            {
                std::cout << "[MainWindow] No audio track at position "
                        << requestedPosition << " (only " << tracks.size()
                        << " available)." << std::endl;
            }
            else
            {
                int streamIndex = tracks[requestedPosition].streamIndex;
                std::cout << "[MainWindow] Switching to audio track " << requestedPosition
                        << " (stream index " << streamIndex << ", "
                        << tracks[requestedPosition].language << ", "
                        << tracks[requestedPosition].codecName << ")" << std::endl;

                m_engine->requestAudioTrackChange(streamIndex);
            }
        }
    
    if(event->key() == Qt::Key_T && m_engine->isOpen())
    {
        auto subs = m_engine->getSubtitleTracks();
        std::cout << "[MainWindow] Subtitle tracks found: " << subs.size() << std::endl;
        for (const auto& s : subs)
        {
            std::cout << "  - stream " << s.streamIndex << ", lang: " << s.language
                    << ", codec: " << s.codecName << std::endl;
        }
    }

    QMainWindow::keyPressEvent(event);

=======
    if (!handleKeyboardShortcut(event))
        QMainWindow::keyPressEvent(event);
}

bool MainWindow::handleKeyboardShortcut(QKeyEvent* event)
{
    const int key = event->key();
    const Qt::KeyboardModifiers modifiers = event->modifiers();
    const bool control = modifiers.testFlag(Qt::ControlModifier);
    const bool alt = modifiers.testFlag(Qt::AltModifier);
    const bool shift = modifiers.testFlag(Qt::ShiftModifier);
    const bool meta = modifiers.testFlag(Qt::MetaModifier);
    const bool noModifiers = !control && !alt && !shift
        && !meta;

    if (control && !alt && !shift && !meta && key == Qt::Key_O)
    {
        onOpenFileClicked();
        event->accept();
        return true;
    }
    if (control && !alt && !shift && !meta && key == Qt::Key_Q)
    {
        close();
        event->accept();
        return true;
    }

    if (noModifiers && key == Qt::Key_Escape && m_isFullscreen)
    {
        toggleFullscreen();
        event->accept();
        return true;
    }
    if (noModifiers && key == Qt::Key_F)
    {
        toggleFullscreen();
        event->accept();
        return true;
    }

    if (!m_engine->isOpen())
        return false;

    if (noModifiers && key == Qt::Key_Space)
    {
        onPlayPauseClicked();
    }
    else if (noModifiers && key == Qt::Key_S)
    {
        onBackClicked();
    }
    else if (noModifiers && key == Qt::Key_N)
    {
        onNextClicked();
    }
    else if (noModifiers && key == Qt::Key_P)
    {
        onPreviousClicked();
    }
    else if (key == Qt::Key_Left || key == Qt::Key_Right)
    {
        double jumpSeconds = 5.0;
        if (control && alt)
            jumpSeconds = 300.0;
        else if (control)
            jumpSeconds = 60.0;
        else if (alt)
            jumpSeconds = 10.0;
        else if (shift)
            jumpSeconds = 5.0;
        else if (modifiers != Qt::NoModifier
                 && !modifiers.testFlag(Qt::KeypadModifier))
            return false;

        const double direction = key == Qt::Key_Right ? 1.0 : -1.0;
        const bool repeated = m_seekFeedbackTimer.isValid() && m_seekFeedbackTimer.elapsed() < 1000;
        const double base = repeated ? m_keyboardSeekTarget : m_engine->getPosition();
        const double target = qBound(0.0, base + direction * jumpSeconds, m_engine->getDuration());
        if (!repeated) m_keyboardSeekTotal = 0;
        m_keyboardSeekTotal += qRound(target - base);
        m_keyboardSeekTarget = target;
        m_seekFeedbackTimer.restart();
        m_engine->requestSeek(target);
        showSeekFeedback(m_keyboardSeekTotal);
    }
    else if (control && !alt && !shift && !meta
             && (key == Qt::Key_Up || key == Qt::Key_Down))
    {
        if (m_volumeSlider)
        {
            const int step = 20;
            const int delta = key == Qt::Key_Up ? step : -step;
            m_volumeSlider->setValue(
                qBound(0, m_volumeSlider->value() + delta, 400));
            showVolumeFeedback(m_volumeSlider->value());
        }
    }
    else if (noModifiers && key == Qt::Key_M)
    {
        onVolumeIconClicked();
    }
    else if (noModifiers && key == Qt::Key_B)
    {
        cycleAudioTrack();
    }
    else if (key == Qt::Key_V && !control && !alt && !meta)
    {
        if (shift)
            toggleSubtitles();
        else
            cycleSubtitleTrack(false);
    }
    else if (alt && !control && !shift && !meta && key == Qt::Key_V)
    {
        cycleSubtitleTrack(true);
    }
    else if (noModifiers && key == Qt::Key_A)
    {
        cycleAspectRatio();
    }
    else if (noModifiers && key == Qt::Key_L)
    {
        const bool enabled = !m_engine->isLoopEnabled();
        m_engine->setLoopEnabled(enabled);
        if (m_loopButton) m_loopButton->setChecked(enabled);
    }
    else if (noModifiers && (key >= Qt::Key_0 && key <= Qt::Key_9))
    {
        const int percentStep = key - Qt::Key_0;
        m_engine->requestSeek(m_engine->getDuration() * percentStep / 10.0);
    }
    else if (noModifiers && (key == Qt::Key_G || key == Qt::Key_H))
    {
        const double adjustment = key == Qt::Key_G ? -0.5 : 0.5;
        m_engine->setSubtitleDelay(m_engine->getSubtitleDelay() + adjustment);
    }
    else if (noModifiers && key == Qt::Key_T)
    {
        showControlsOverlay();
    }
    else
        return false;

    event->accept();
    return true;
>>>>>>> private/main
}

void MainWindow::onRenderFrame()
{
    m_frameCount++;

    if (m_frameCount > 120 && !m_engine->isPlaying())
    {
<<<<<<< HEAD
=======
        savePlaybackPosition(true);
        m_currentMediaPath.clear();
>>>>>>> private/main
        stopPlayback();
        m_metadataLabel->setText("Playback complete.");
        return;
    }

    m_engine->renderNextFrame();
}

void MainWindow::onProgressUpdateTick()
{
    if(!m_engine->isOpen()) return;
<<<<<<< HEAD
=======

    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (!m_userIsSeeking && m_appSettings->resumePlayback() &&
        now - m_lastPositionSaveMs >= 10000)
    {
        savePlaybackPosition();
        m_lastPositionSaveMs = now;
    }

    if (m_qualityBadgeLabel)
    {
        QString decoderStatus;
        switch (m_engine->getVideoDecodeMode())
        {
            case PlaybackEngine::VideoDecodeMode::D3D11VA:
                decoderStatus = "D3D11 hardware";
                break;
            case PlaybackEngine::VideoDecodeMode::Software:
                decoderStatus = "Software (CPU)";
                break;
            case PlaybackEngine::VideoDecodeMode::Unknown:
            default:
                decoderStatus = "Decoder: checking";
                break;
        }
        decoderStatus += QString(" | V %1/%2 Q%3")
            .arg(m_engine->getRenderedVideoFrameCount())
            .arg(m_engine->getDecodedVideoFrameCount())
            .arg(m_engine->getQueuedVideoFrameCount());
        if (m_qualityBadgeLabel->text() != decoderStatus)
            m_qualityBadgeLabel->setText(decoderStatus);
        m_qualityBadgeLabel->adjustSize();
        m_qualityBadgeLabel->move(
            m_controlsOverlay->width() - m_qualityBadgeLabel->width() - 24, 18);
        m_qualityBadgeLabel->raise();
        m_qualityBadgeLabel->setVisible(false);
    }

>>>>>>> private/main
    if(m_userIsSeeking) return;

    double position = m_engine->getPosition();
    double duration = m_engine->getDuration();

    if(duration <= 0.0) return;

    auto formatTime = [](double seconds) -> QString
    {
        int total = (int)seconds;
        int h = total / 3600;
        int m = (total % 3600) / 60;
        int s = total % 60;
        return QString("%1:%2:%3")
            .arg(h)
            .arg(m, 2, 10, QChar('0'))
            .arg(s, 2, 10, QChar('0'));
    };

    m_currentTimeLabel->setText(formatTime(position));
    m_totalTimeLabel->setText(formatTime(duration));

    double fraction = position / duration;
    if(fraction < 0.0) fraction = 0.0;
    if(fraction > 1.0) fraction = 1.0;

    m_progressSlider->blockSignals(true);
    m_progressSlider->setValue(static_cast<int>(fraction * 1000));
    m_progressSlider->blockSignals(false);
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent* event)
{
<<<<<<< HEAD
    toggleFullscreen();
    event->accept();
=======
    if (m_stack && m_stack->currentWidget() == m_playerScreen)
    {
        toggleFullscreen();
        event->accept();
        return;
    }
    QMainWindow::mouseDoubleClickEvent(event);
>>>>>>> private/main
}

void MainWindow::toggleFullscreen()
{
    if (m_isFullscreen)
    {
        setWindowFlag(Qt::FramelessWindowHint, false);
        show();
        showNormal();
        setGeometry(m_normalGeometry);
<<<<<<< HEAD
=======
#ifdef Q_OS_WIN
        applyBlackNativeCaptionBar(this);
#endif
>>>>>>> private/main
        m_isFullscreen = false;
    }
    else
    {
        m_normalGeometry = geometry();
        setWindowFlag(Qt::FramelessWindowHint, true);
        show();
        if (QScreen* scr = screen())
        {
            const int overscan = 2;
            setGeometry(scr->geometry().adjusted(-overscan, -overscan, overscan, overscan));
        }
        m_isFullscreen = true;
    }
}

void MainWindow::updateMetadataDisplay(const QString& filepath)
{
    SumPlayer::MediaProbe probe;
    probe.probe(filepath.toStdString());

    QString text = QString(
        "%1  |  %2x%3 @ %4fps  |  %5  |  %6ch @%7Hz  |  %8")
        .arg(QFileInfo(filepath).fileName())
        .arg(probe.getVideoWidth())
        .arg(probe.getVideoHeight())
        .arg(probe.getFrameRate(), 0, 'f', 3)
        .arg(QString::fromStdString(probe.getVideoCodec()))
        .arg(probe.getAudioChannels())
        .arg(probe.getAudioSampleRate())
        .arg(QString::fromStdString(probe.getAudioCodec()));

    m_metadataLabel->setText(text);
}

}
