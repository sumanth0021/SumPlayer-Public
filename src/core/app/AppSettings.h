#pragma once
#include <string>
#include <QJsonObject>

namespace SameknPlayer
{
    class AppSettings
    {
    public:
        AppSettings();

        void load();
        void save();

        double getSubtitleFontScale() const;
        void setSubtitleFontScale(double scale);

        int getDefaultVolume() const;
        void setDefaultVolume(int volume);

        std::string getThemeId() const;
        void setThemeId(const std::string& themeId);
        bool resumePlayback() const;
        void setResumePlayback(bool enabled);
        bool rememberLastVideo() const;
        void setRememberLastVideo(bool enabled);
        QString lastVideo() const;
        void setLastVideo(const QString& path);
        double playbackPosition(const QString& path) const;
        void setPlaybackPosition(const QString& path, double seconds);

    private:
        std::string getSettingsFilePath() const;

        double m_subtitleFontScale;
        int m_defaultVolume;
        std::string m_themeId;
        bool m_resumePlayback = false;
        bool m_rememberLastVideo = false;
        QString m_lastVideo;
        QJsonObject m_playbackPositions;
    };
}
