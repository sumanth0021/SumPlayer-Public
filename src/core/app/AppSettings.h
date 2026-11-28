#pragma once
#include <string>
<<<<<<< HEAD
=======
#include <QJsonObject>
>>>>>>> private/main

namespace SumPlayer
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

<<<<<<< HEAD
=======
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

>>>>>>> private/main
    private:
        std::string getSettingsFilePath() const;

        double m_subtitleFontScale;
        int m_defaultVolume;
<<<<<<< HEAD
    };
}
=======
        std::string m_themeId;
        bool m_resumePlayback = false;
        bool m_rememberLastVideo = false;
        QString m_lastVideo;
        QJsonObject m_playbackPositions;
    };
}
>>>>>>> private/main
