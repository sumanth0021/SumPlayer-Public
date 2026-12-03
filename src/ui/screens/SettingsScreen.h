#pragma once
#include <QWidget>
#include <vector>

class QSlider;
class QLabel;
class QPushButton;
class QHBoxLayout;

namespace SameknPlayer
{
    class AppSettings;
    class ThemeManager;

    class SettingsScreen : public QWidget
    {
        Q_OBJECT
    public:
        explicit SettingsScreen(AppSettings* settings, ThemeManager* themeManager, QWidget* parent = nullptr);
        void setSubtitleFontScale(double scale);

    signals:
        void backRequested();
        void subtitleFontScaleChanged(double scale);
        void defaultVolumeChanged(int volume);
        void themeSelected(QString themeId);

    private:
        void onFontScaleChanged(int sliderValue);
        void onVolumeChanged(int sliderValue);
        void onThemeButtonClicked(const QString& themeId);
        void refreshThemeButtonStyles();
        void rebuildThemeButtonRow();
        void onLoadCustomThemeClicked();

        AppSettings* m_settings;
        ThemeManager* m_themeManager;
        QSlider* m_fontScaleSlider;
        QLabel* m_fontScaleLabel;
        QSlider* m_volumeSlider;
        QLabel* m_volumeLabel;

        QHBoxLayout* m_themeRow = nullptr;
        std::vector<QPushButton*> m_themeButtons;
        std::vector<QString> m_themeButtonIds;
    };
}
