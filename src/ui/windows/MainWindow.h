#pragma once

#include <QMainWindow>
<<<<<<< HEAD
#include <QRect>
#include <QString>
=======
#include <QPointer>
#include <QRect>
#include <QString>
#include <QMap>
#include <QElapsedTimer>
>>>>>>> private/main

#include <vector>

class QLabel;
class QKeyEvent;
class QMouseEvent;
<<<<<<< HEAD
=======
class QMenu;
class QGraphicsOpacityEffect;
class QPropertyAnimation;
>>>>>>> private/main
class QPushButton;
class QSlider;
class QStackedWidget;
class QTimer;
<<<<<<< HEAD
class QWidget;
=======
class QVariantAnimation;
class QWidget;
class QVBoxLayout;
>>>>>>> private/main

namespace SumPlayer
{

class AppSettings;
class AudioOutput;
class ClickableSlider;
class HomeScreen;
class PlaybackEngine;
class PlaylistDetailScreen;
class PlaylistManager;
class SettingsScreen;
class VideoWidget;
<<<<<<< HEAD
=======
class ThemeManager;
struct PlayerTheme;
>>>>>>> private/main

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
<<<<<<< HEAD
=======

    void applyTheme(const QString& themeId);

>>>>>>> private/main
private slots:
    void onOpenFileClicked();
    void onRenderFrame();
    void onPlayPauseClicked();
    void onVolumeChanged(int value);
    void onProgressUpdateTick();
    void onSeekSliderPressed();
    void onSeekSliderReleased();
<<<<<<< HEAD
    
=======
    void onLiveScrubTick();
>>>>>>> private/main

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

<<<<<<< HEAD


=======
>>>>>>> private/main
private:
    void updateMetadataDisplay(const QString& filepath);
    void stopPlayback();
    void onHomeOpenFileRequested();
    void onPlaylistOpenRequested(int playlistIndex);
    void onPlaylistItemPlayRequested(int itemIndex, const QString& filepath);
    void navigateTo(QWidget* Screen);
    void navigateBack();
    void onBackClicked();
    void onAudioTrackSelected(int streamIndex);
    void onSubtitleTrackSelected(int streamIndex);
<<<<<<< HEAD
=======
    void cycleAudioTrack();
    void cycleSubtitleTrack(bool reverse);
    void toggleSubtitles();
    void cycleAspectRatio();
    void showPlaybackFeedback(bool playing);
    void showVolumeFeedback(int volume);
    void showSeekFeedback(int seconds);
    void updateFeedbackPosition();
    void showPausedTitleOverlay();
    void hidePausedTitleOverlay();
>>>>>>> private/main
    void onLoadSubtitleFileClicked();
    void playFromPlaylist(int playlistIndex, int itemIndex);
    void onNextClicked();
    void onPreviousClicked();
<<<<<<< HEAD
    
    void showControlsOverlay();
    void hideControlsOverlay();
    void toggleFullscreen();

    void onVolumeIconClicked();
    QPushButton* m_volumeIconButton;
    int m_lastNonZeroVolume = 200;
    QPushButton* m_fullscreenButton;


    int m_currentPlaylistIndex = -1;
    int m_currentItemIndex = -1;

    

    QTimer* m_hideControlsTimer;
    QPushButton* m_nextButton;
    QPushButton* m_previousButton;
    QPushButton* m_aspectRatioButton;
    QPushButton* m_loopButton;
    QPushButton* m_audioTrackButton;
    QPushButton* m_subtitleTrackButton;
    QPushButton*  m_playPauseButton;
=======
    bool beginPlayback(const QString& filePath, const QString& title);
    void savePlaybackPosition(bool completed = false);

    void showControlsOverlay(bool restartHideTimer = true);
    void hideControlsOverlay();
    void showControlsMenu(QMenu& menu, QPushButton* anchor);
    void setPlaybackCursorHidden(bool hidden);
    void toggleFullscreen();

    void rebuildPlayerControls(const PlayerTheme& theme);
    void applyThemeStyling(const PlayerTheme& theme);
    void bindRoles(const QMap<QString, QWidget*>& roles);
    void installHoverTrackingRecursive(QWidget* widget);
    void installKeyboardShortcutFilterRecursive(QWidget* widget);
    bool handleKeyboardShortcut(QKeyEvent* event);
    void updateVideoOutputSize();
    void fadeInVideoTitleOnOpen();
    void startVideoTitleFade();
    void cancelTitleOpenFade();
    void restoreLegacyControls(bool resync);

    void openAudioMenu();
    void openSubtitleMenu();
    void openAspectRatioMenu();
    void autoLoadMatchingSubtitle(const QString& mediaFilePath);

    void onVolumeIconClicked();
    void updateVolumeIcon(int value);
    void animateButtonIcon(QPushButton* button, bool pressed);
    void transitionPlayPauseIcon(const QString& iconName);
    QPushButton* m_volumeIconButton = nullptr;
    QPointer<QVariantAnimation> m_volumeIconTransition;
    QString m_displayedVolumeIconName;
    QString m_pendingVolumeIconName;
    int m_lastNonZeroVolume = 200;
    int m_currentVolumeValue = 200;
    QPushButton* m_fullscreenButton = nullptr;

    int m_currentPlaylistIndex = -1;
    int m_currentItemIndex = -1;
    int m_lastSubtitleStreamIndex = -1;
    QString m_lastExternalSubtitlePath;

    QTimer* m_hideControlsTimer;
    QPushButton* m_nextButton = nullptr;
    QPushButton* m_previousButton = nullptr;
    QPushButton* m_aspectRatioButton = nullptr;
    QPushButton* m_loopButton = nullptr;
    QPushButton* m_audioTrackButton = nullptr;
    QPushButton* m_subtitleTrackButton = nullptr;
    QPushButton* m_playPauseButton = nullptr;
>>>>>>> private/main
    QStackedWidget* m_stack;
    HomeScreen*   m_homeScreen;
    QWidget*   m_playerScreen;
    QLabel*         m_metadataLabel;
<<<<<<< HEAD
    QSlider*      m_volumeSlider;
    ClickableSlider* m_progressSlider;
=======
    QSlider*      m_volumeSlider = nullptr;
    ClickableSlider* m_progressSlider = nullptr;
>>>>>>> private/main
    QTimer*  m_progressTimer;
    VideoWidget*    m_videoWidget;
    PlaybackEngine* m_engine;
    PlaylistDetailScreen* m_playlistDetailScreen;
    std::vector<QWidget*> m_navigationHistory;
<<<<<<< HEAD
    QPushButton* m_backButton;
=======
    QPushButton* m_backButton = nullptr;
>>>>>>> private/main
    PlaylistManager* m_playlistManager;
    AudioOutput*    m_audioOutput;
    QTimer*         m_renderTimer;
    AppSettings* m_appSettings;
    SettingsScreen* m_settingsScreen;
    int             m_frameCount;
<<<<<<< HEAD
    bool m_userIsSeeking;

    bool m_isFullscreen = false;

    QRect m_normalGeometry;
    

    QLabel* m_titleLabel;
    QLabel* m_currentTimeLabel;
    QLabel* m_totalTimeLabel;
    QWidget* m_topBar;
    QWidget* m_bottomBar;
    QWidget* m_controlsOverlay;
    QString m_lastUpdatedFilename;


=======
    bool m_userIsSeeking = false;
    QTimer* m_liveScrubTimer = nullptr;
    int m_lastLiveScrubValue = -1;

    bool m_isFullscreen = false;
    QRect m_normalGeometry;

    QLabel* m_titleLabel = nullptr;
    QLabel* m_playbackFeedbackLabel = nullptr;
    QLabel* m_volumeFeedbackPercent = nullptr;
    bool m_feedbackIsVolume = false;
    QElapsedTimer m_seekFeedbackTimer;
    double m_keyboardSeekTarget = 0.0;
    int m_keyboardSeekTotal = 0;
    QPointer<QGraphicsOpacityEffect> m_playbackFeedbackOpacity;
    QPointer<QPropertyAnimation> m_playbackFeedbackAnimation;
    QPointer<QVariantAnimation> m_feedbackIconScaleAnimation;
    QString m_feedbackVolumeIconName;
    QLabel* m_pausedTitleOverlay = nullptr;
    QTimer* m_pausedTitleTimer = nullptr;
    QPointer<QGraphicsOpacityEffect> m_titleOpenOpacity;
    QPointer<QPropertyAnimation> m_titleOpenFade;
    bool m_titleOpeningFadeActive = false;
    bool m_controlsMenuOpen = false;
    bool m_titleOpenFadeStarted = false;
    QLabel* m_currentTimeLabel = nullptr;
    QLabel* m_totalTimeLabel = nullptr;
    QString m_currentTitleText = "File Title";
    QString m_currentMediaPath;
    qint64 m_lastPositionSaveMs = 0;

    QWidget* m_controlsOverlay;
    QPointer<QGraphicsOpacityEffect> m_controlsOverlayOpacity;
    QPointer<QPropertyAnimation> m_controlsOverlayFade;
    bool m_controlsOverlayShouldHide = false;
    bool m_playbackCursorHidden = false;
    QWidget* m_topBar = nullptr;
    QWidget* m_bottomBar = nullptr;
    QVBoxLayout* m_controlsOverlayLayout = nullptr;

    QPushButton* m_settingsButton = nullptr;
    // Custom player themes may delete the built-in overlay widgets. QPointer
    // becomes null when that happens, so playback callbacks can safely skip it.
    QPointer<QLabel> m_qualityBadgeLabel;

    QString m_lastUpdatedFilename;

    // Built-in controls stay alive when a declarative theme is active, so
    // switching themes can safely restore the original overlay widgets.
    struct LegacyControls
    {
        QPushButton* back = nullptr;
        QPushButton* playPause = nullptr;
        QPushButton* previous = nullptr;
        QPushButton* next = nullptr;
        QPushButton* volumeIcon = nullptr;
        QPushButton* subtitleTrack = nullptr;
        QPushButton* audioTrack = nullptr;
        QPushButton* loop = nullptr;
        QPushButton* aspectRatio = nullptr;
        QPushButton* fullscreen = nullptr;
        QLabel* title = nullptr;
        QLabel* currentTime = nullptr;
        QLabel* totalTime = nullptr;
        ClickableSlider* progress = nullptr;
        QSlider* volume = nullptr;
    };
    LegacyControls m_legacyControls;
    QPointer<QWidget> m_declarativeRoot;
    QWidget* m_middleSpacer = nullptr;

    ThemeManager* m_themeManager = nullptr;
>>>>>>> private/main
};

}
