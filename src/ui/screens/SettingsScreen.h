#pragma once
#include <QWidget>
<<<<<<< HEAD

class QSlider;
class QLabel;
=======
#include <vector>

class QSlider;
class QLabel;
class QPushButton;
class QHBoxLayout;
>>>>>>> private/main

namespace SumPlayer
{
    class AppSettings;
<<<<<<< HEAD
=======
    class ThemeManager;
>>>>>>> private/main

    class SettingsScreen : public QWidget
    {
        Q_OBJECT
    public:
<<<<<<< HEAD
        explicit SettingsScreen(AppSettings* settings, QWidget* parent = nullptr);
=======
        explicit SettingsScreen(AppSettings* settings, ThemeManager* themeManager, QWidget* parent = nullptr);
        void setSubtitleFontScale(double scale);
>>>>>>> private/main

    signals:
        void backRequested();
        void subtitleFontScaleChanged(double scale);
        void defaultVolumeChanged(int volume);
<<<<<<< HEAD
=======
        void themeSelected(QString themeId);
>>>>>>> private/main

    private:
        void onFontScaleChanged(int sliderValue);
        void onVolumeChanged(int sliderValue);
<<<<<<< HEAD

        AppSettings* m_settings;
=======
        void onThemeButtonClicked(const QString& themeId);
        void refreshThemeButtonStyles();
        void rebuildThemeButtonRow();
        void onLoadCustomThemeClicked();

        AppSettings* m_settings;
        ThemeManager* m_themeManager;
>>>>>>> private/main
        QSlider* m_fontScaleSlider;
        QLabel* m_fontScaleLabel;
        QSlider* m_volumeSlider;
        QLabel* m_volumeLabel;
<<<<<<< HEAD
=======

        QHBoxLayout* m_themeRow = nullptr;
        std::vector<QPushButton*> m_themeButtons;
        std::vector<QString> m_themeButtonIds;
>>>>>>> private/main
    };
}
