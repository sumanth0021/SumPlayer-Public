#include "core/app/AppSettings.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
<<<<<<< HEAD
=======
#include <QSaveFile>
>>>>>>> private/main
#include <iostream>

namespace SumPlayer
{
    AppSettings::AppSettings()
        : m_subtitleFontScale(1.0)
        , m_defaultVolume(200)
<<<<<<< HEAD
=======
        , m_themeId("standard")
>>>>>>> private/main
    {
        load();
    }

    std::string AppSettings::getSettingsFilePath() const
    {
        QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(appDataDir);
        return (appDataDir + "/settings.json").toStdString();
    }

    void AppSettings::load()
    {
        QFile file(QString::fromStdString(getSettingsFilePath()));
        if (!file.open(QIODevice::ReadOnly))
        {
            std::cout << "[AppSettings] No settings file found, using defaults." << std::endl;
            return;
        }

        QByteArray data = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isObject())
        {
            std::cout << "[AppSettings] Settings file is corrupted, using defaults." << std::endl;
            return;
        }

        QJsonObject obj = doc.object();
        m_subtitleFontScale = obj.value("subtitleFontScale").toDouble(1.0);
        m_defaultVolume = obj.value("defaultVolume").toInt(200);
<<<<<<< HEAD
=======
        m_themeId = obj.value("themeId").toString("standard").toStdString();
        m_resumePlayback = obj.value("resumePlayback").toBool(false);
        m_rememberLastVideo = obj.value("rememberLastVideo").toBool(false);
        m_lastVideo = obj.value("lastVideo").toString();
        m_playbackPositions = obj.value("playbackPositions").toObject();
>>>>>>> private/main

        std::cout << "[AppSettings] Loaded settings from " << getSettingsFilePath() << std::endl;
    }

    void AppSettings::save()
    {
        QJsonObject obj;
        obj["subtitleFontScale"] = m_subtitleFontScale;
        obj["defaultVolume"] = m_defaultVolume;
<<<<<<< HEAD

        QJsonDocument doc(obj);

        QFile file(QString::fromStdString(getSettingsFilePath()));
=======
        obj["themeId"] = QString::fromStdString(m_themeId);
        obj["resumePlayback"] = m_resumePlayback;
        obj["rememberLastVideo"] = m_rememberLastVideo;
        obj["lastVideo"] = m_lastVideo;
        obj["playbackPositions"] = m_playbackPositions;

        QJsonDocument doc(obj);

        QSaveFile file(QString::fromStdString(getSettingsFilePath()));
>>>>>>> private/main
        if (!file.open(QIODevice::WriteOnly))
        {
            std::cout << "[AppSettings] Failed to save settings." << std::endl;
            return;
        }

        file.write(doc.toJson());
<<<<<<< HEAD
        file.close();
=======
        if (!file.commit())
            std::cout << "[AppSettings] Failed to commit settings." << std::endl;
>>>>>>> private/main

        std::cout << "[AppSettings] Settings saved." << std::endl;
    }

    double AppSettings::getSubtitleFontScale() const { return m_subtitleFontScale; }
    void AppSettings::setSubtitleFontScale(double scale) { m_subtitleFontScale = scale; save(); }

    int AppSettings::getDefaultVolume() const { return m_defaultVolume; }
    void AppSettings::setDefaultVolume(int volume) { m_defaultVolume = volume; save(); }
<<<<<<< HEAD
}
=======

    std::string AppSettings::getThemeId() const { return m_themeId; }
    void AppSettings::setThemeId(const std::string& themeId) { m_themeId = themeId; save(); }
    bool AppSettings::resumePlayback() const { return m_resumePlayback; }
    void AppSettings::setResumePlayback(bool enabled) { m_resumePlayback = enabled; save(); }
    bool AppSettings::rememberLastVideo() const { return m_rememberLastVideo; }
    void AppSettings::setRememberLastVideo(bool enabled) { m_rememberLastVideo = enabled; save(); }
    QString AppSettings::lastVideo() const { return m_lastVideo; }
    void AppSettings::setLastVideo(const QString& path) { m_lastVideo = path; save(); }
    double AppSettings::playbackPosition(const QString& path) const { return m_playbackPositions.value(path).toDouble(0); }
    void AppSettings::setPlaybackPosition(const QString& path, double seconds)
    {
        if (seconds <= 0) m_playbackPositions.remove(path);
        else m_playbackPositions.insert(path, seconds);
        save();
    }
}
>>>>>>> private/main
