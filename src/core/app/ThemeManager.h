#pragma once
#include <vector>
#include <QString>
#include <QJsonObject>
#include "PlayerTheme.h"

namespace SameknPlayer
{
    class ThemeManager
    {
    public:
        ThemeManager();

        const std::vector<PlayerTheme>& getThemes() const { return m_themes; }
        const PlayerTheme& getActiveTheme() const { return m_themes[m_activeIndex]; }
        void setActiveThemeById(const QString& id);
        void reloadThemes();

        static QString getCustomThemesFolder();
        bool validateThemeFile(const QString& filePath, QString& outErrorMessage) const;

    private:
        void loadThemesFromFolder(const QString& folderPath);
        bool parseThemeFile(const QString& filePath, PlayerTheme& outTheme) const;
        QJsonObject buildDefaultRoot(const PlayerTheme& theme) const;

        std::vector<PlayerTheme> m_themes;
        int m_activeIndex = 0;
    };
}
