#include "core/app/ThemeManager.h"
#include <QCoreApplication>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <iostream>

namespace SameknPlayer
{
#if 0 // Replaced experimental widget-tree theme loader; retained temporarily as migration reference.
    ThemeManager::ThemeManager()
    {
        loadThemesFromFolder(QDir(QCoreApplication::applicationDirPath()).filePath("assets/themes"));

        QString customDir = getCustomThemesFolder();
        QDir().mkpath(customDir);
        loadThemesFromFolder(customDir);

        if (m_themes.empty())
        {
            PlayerTheme fallback;
            fallback.id = "standard";
            fallback.displayName = "Standard (Default)";
            fallback.rootNode = buildDefaultRoot();
            m_themes.push_back(fallback);
        }
    }

    QString ThemeManager::getCustomThemesFolder()
    {
        return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/themes/custom";
    }

    QJsonObject ThemeManager::buildDefaultRoot() const
    {
        // Safety-net UI used only if a theme file is missing "root" entirely
        // (e.g. an id/displayName-only file). Mirrors the original design.
        QJsonObject progressRow{
            {"type","container"}, {"direction","row"}, {"spacing",8},
            {"children", QJsonArray{
                QJsonObject{{"type","label"},{"role","currentTime"},{"text","0:00:00"},
                    {"style", QJsonObject{{"color","#cccccc"},{"fontSize",12}}}},
                QJsonObject{{"type","slider"},{"role","progressSlider"}},
                QJsonObject{{"type","label"},{"role","totalTime"},{"text","0:00:00"},
                    {"style", QJsonObject{{"color","#cccccc"},{"fontSize",12}}}}
            }}
        };

        QJsonObject controlsRow{
            {"type","container"}, {"direction","row"}, {"spacing",8},
            {"children", QJsonArray{
                QJsonObject{{"type","button"},{"role","previous"},{"icon","skip-back.svg"},{"size",36}},
                QJsonObject{{"type","button"},{"role","playPause"},{"icon","pause.svg"},{"size",36}},
                QJsonObject{{"type","button"},{"role","next"},{"icon","skip-forward.svg"},{"size",36}},
                QJsonObject{{"type","spacer"},{"mode","space"},{"size",15}},
                QJsonObject{{"type","button"},{"role","volumeIcon"},{"icon","volume.svg"},{"size",36}},
                QJsonObject{{"type","slider"},{"role","volumeSlider"},{"max",400},{"width",100}},
                QJsonObject{{"type","spacer"},{"mode","stretch"}},
                QJsonObject{{"type","button"},{"role","subtitleTrack"},{"icon","subtitles.svg"},{"size",36}},
                QJsonObject{{"type","button"},{"role","audioTrack"},{"icon","audio.svg"},{"size",36}},
                QJsonObject{{"type","button"},{"role","loop"},{"icon","loop.svg"},{"size",36},{"checkable",true}},
                QJsonObject{{"type","button"},{"role","aspectRatio"},{"icon","aspect-ratio.svg"},{"size",36}},
                QJsonObject{{"type","button"},{"role","fullscreen"},{"icon","fullscreen.svg"},{"size",36}}
            }}
        };

        QJsonObject bottomBar{
            {"type","container"}, {"direction","column"}, {"spacing",8},
            {"margins", QJsonObject{{"left",25},{"top",40},{"right",25},{"bottom",15}}},
            {"style", QJsonObject{{"background","qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(0,0,0,0),stop:1 rgba(0,0,0,190))"}}},
            {"children", QJsonArray{ progressRow, controlsRow }}
        };

        QJsonObject topBar{
            {"type","container"}, {"direction","row"},
            {"margins", QJsonObject{{"left",25},{"top",20},{"right",25},{"bottom",40}}},
            {"style", QJsonObject{{"background","qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 rgba(0,0,0,180),stop:1 rgba(0,0,0,0))"}}},
            {"children", QJsonArray{
                QJsonObject{
                    {"type","container"}, {"direction","column"},
                    {"children", QJsonArray{
                        QJsonObject{{"type","button"},{"role","backButton"},{"icon","back.svg"},{"size",36}},
                        QJsonObject{{"type","label"},{"role","titleLabel"},{"text","File Title"},
                            {"style", QJsonObject{{"color","rgba(255,255,255,0.51)"},{"fontSize",36},{"fontWeight","bold"}}}}
                    }}
                },
                QJsonObject{{"type","spacer"},{"mode","stretch"}}
            }}
        };

        return QJsonObject{
            {"type","container"}, {"direction","column"}, {"spacing",0},
            {"children", QJsonArray{ topBar, QJsonObject{{"type","spacer"},{"mode","stretch"}}, bottomBar }}
        };
    }

    void ThemeManager::loadThemesFromFolder(const QString& folderPath)
    {
        QDir dir(folderPath);
        if (!dir.exists()) return;

        for (const QString& fileName : dir.entryList(QStringList() << "*.json", QDir::Files))
        {
            PlayerTheme theme;
            if (parseThemeFile(dir.filePath(fileName), theme))
            {
                bool duplicate = false;
                for (const auto& existing : m_themes)
                    if (existing.id == theme.id) { duplicate = true; break; }
                if (!duplicate) m_themes.push_back(theme);
            }
            else
            {
                std::cout << "[ThemeManager] Skipped invalid theme file: " << fileName.toStdString() << std::endl;
            }
        }
    }

    bool ThemeManager::parseThemeFile(const QString& filePath, PlayerTheme& outTheme) const
    {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) return false;

        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (!doc.isObject()) return false;

        QJsonObject obj = doc.object();
        if (!obj.contains("id") || !obj.contains("displayName")) return false;

        outTheme.id = obj.value("id").toString();
        outTheme.displayName = obj.value("displayName").toString();
        if (outTheme.id.trimmed().isEmpty() || outTheme.displayName.trimmed().isEmpty()) return false;

        QJsonValue rootVal = obj.value("root");
        outTheme.rootNode = (rootVal.isObject() && rootVal.toObject().contains("type"))
            ? rootVal.toObject()
            : buildDefaultRoot();

        return true;
    }

    bool ThemeManager::validateThemeFile(const QString& filePath, QString& outErrorMessage) const
    {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) { outErrorMessage = "Could not open the file."; return false; }

        QJsonParseError parseError;
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError)
        {
            outErrorMessage = "Invalid JSON: " + parseError.errorString();
            return false;
        }
        if (!doc.isObject()) { outErrorMessage = "Theme file must contain a JSON object."; return false; }

        QJsonObject obj = doc.object();
        if (!obj.contains("id") || obj.value("id").toString().trimmed().isEmpty())
        {
            outErrorMessage = "Theme file is missing a valid \"id\" field.";
            return false;
        }
        if (!obj.contains("displayName") || obj.value("displayName").toString().trimmed().isEmpty())
        {
            outErrorMessage = "Theme file is missing a valid \"displayName\" field.";
            return false;
        }
        for (const auto& existing : m_themes)
        {
            if (existing.id == obj.value("id").toString())
            {
                outErrorMessage = "A theme with id \"" + existing.id + "\" already exists.";
                return false;
            }
        }

        PlayerTheme test;
        if (!parseThemeFile(filePath, test))
        {
            outErrorMessage = "Theme file could not be parsed.";
            return false;
        }
        return true;
    }

    void ThemeManager::setActiveThemeById(const QString& id)
    {
        for (size_t i = 0; i < m_themes.size(); i++)
            if (m_themes[i].id == id) { m_activeIndex = (int)i; return; }
    }

    void ThemeManager::reloadThemes()
    {
        QString activeId = m_themes[m_activeIndex].id;
        m_themes.clear();
        m_activeIndex = 0;

        loadThemesFromFolder(QDir(QCoreApplication::applicationDirPath()).filePath("assets/themes"));
        loadThemesFromFolder(getCustomThemesFolder());

        setActiveThemeById(activeId);
    }
#endif

    namespace
    {
        PlayerTheme::ControlLayout controlLayoutFromString(const QString& value, bool* valid = nullptr)
        {
            const QString layout = value.trimmed().toLower();
            if (layout == "standard") { if (valid) *valid = true; return PlayerTheme::ControlLayout::Standard; }
            if (layout == "centered") { if (valid) *valid = true; return PlayerTheme::ControlLayout::Centered; }
            if (layout == "compact") { if (valid) *valid = true; return PlayerTheme::ControlLayout::Compact; }
            if (layout == "stacked") { if (valid) *valid = true; return PlayerTheme::ControlLayout::Stacked; }
            if (valid) *valid = false;
            return PlayerTheme::ControlLayout::Standard;
        }
    }

    ThemeManager::ThemeManager() { reloadThemes(); }

    QString ThemeManager::getCustomThemesFolder()
    {
        return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/themes/custom";
    }

    bool ThemeManager::parseThemeFile(const QString& path, PlayerTheme& theme) const
    {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return false;
        const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
        if (!document.isObject()) return false;
        const QJsonObject object = document.object();
        theme.id = object.value("id").toString().trimmed();
        theme.displayName = object.value("displayName").toString().trimmed();
        if (theme.id.isEmpty() || theme.displayName.isEmpty()) return false;
        bool validLayout = false;
        theme.controlLayout = controlLayoutFromString(object.value("controlLayout").toString("standard"), &validLayout);
        if (!validLayout) return false;
        theme.backgroundColor = object.value("backgroundColor").toString(theme.backgroundColor);
        theme.overlayColor = object.value("overlayColor").toString(theme.overlayColor);
        theme.primaryColor = object.value("primaryColor").toString(theme.primaryColor);
        theme.secondaryColor = object.value("secondaryColor").toString(theme.secondaryColor);
        theme.accentColor = object.value("accentColor").toString(theme.accentColor);
        theme.sliderTrackColor = object.value("sliderTrackColor").toString(theme.sliderTrackColor);
        theme.fontFamily = object.value("fontFamily").toString();
        theme.borderRadius = object.value("borderRadius").toInt(theme.borderRadius);
        theme.iconSetFolder = object.value("iconSetFolder").toString();
        const QJsonObject root = object.value("root").toObject();
        theme.rootNode = root.contains("type") ? root : buildDefaultRoot(theme);
        return theme.borderRadius >= 0;
    }

    QJsonObject ThemeManager::buildDefaultRoot(const PlayerTheme& theme) const
    {
        const QJsonObject textStyle{{"color", theme.secondaryColor}, {"fontSize", 12}, {"fontFamily", theme.fontFamily}};
        const QJsonObject buttonStyle{{"hoverBackground", theme.secondaryColor + "40"}, {"borderRadius", theme.borderRadius}};
        const QJsonObject sliderStyle{{"color", theme.primaryColor}, {"trackColor", theme.sliderTrackColor}};
        const QJsonObject progress{{"type", "container"}, {"direction", "row"}, {"spacing", 8}, {"children", QJsonArray{
            QJsonObject{{"type", "label"}, {"role", "currentTime"}, {"text", "0:00:00"}, {"style", textStyle}},
            QJsonObject{{"type", "slider"}, {"role", "progressSlider"}, {"style", sliderStyle}},
            QJsonObject{{"type", "label"}, {"role", "totalTime"}, {"text", "0:00:00"}, {"style", textStyle}}
        }}};
        const QJsonObject controls{{"type", "container"}, {"direction", "row"}, {"spacing", 8}, {"children", QJsonArray{
            QJsonObject{{"type", "button"}, {"role", "previous"}, {"icon", "skip-back.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "playPause"}, {"icon", "pause.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "next"}, {"icon", "skip-forward.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "spacer"}, {"mode", "space"}, {"size", 15}},
            QJsonObject{{"type", "button"}, {"role", "volumeIcon"}, {"icon", "volume.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "slider"}, {"role", "volumeSlider"}, {"max", 400}, {"width", 100}, {"style", sliderStyle}},
            QJsonObject{{"type", "spacer"}, {"mode", "stretch"}},
            QJsonObject{{"type", "button"}, {"role", "subtitleTrack"}, {"icon", "subtitles.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "audioTrack"}, {"icon", "audio.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "loop"}, {"icon", "loop.svg"}, {"checkable", true}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "aspectRatio"}, {"icon", "aspect-ratio.svg"}, {"style", buttonStyle}},
            QJsonObject{{"type", "button"}, {"role", "fullscreen"}, {"icon", "fullscreen.svg"}, {"style", buttonStyle}}
        }}};
        const QJsonObject top{{"type", "container"}, {"direction", "row"}, {"margins", QJsonObject{{"left",25},{"top",20},{"right",25},{"bottom",40}}}, {"children", QJsonArray{
            QJsonObject{{"type", "container"}, {"direction", "column"}, {"children", QJsonArray{
                QJsonObject{{"type", "button"}, {"role", "backButton"}, {"icon", "back.svg"}, {"style", buttonStyle}},
                QJsonObject{{"type", "label"}, {"role", "titleLabel"}, {"text", "File Title"}, {"style", QJsonObject{{"color",theme.secondaryColor},{"fontSize",36},{"fontWeight","bold"},{"fontFamily",theme.fontFamily}}}}
            }}}, QJsonObject{{"type", "spacer"}, {"mode", "stretch"}}
        }}};
        const QJsonObject bottom{{"type", "container"}, {"direction", "column"}, {"spacing", 8}, {"margins", QJsonObject{{"left",25},{"top",40},{"right",25},{"bottom",15}}}, {"style", QJsonObject{{"background",theme.overlayColor}}}, {"children", QJsonArray{progress, controls}}};
        return QJsonObject{{"type", "container"}, {"direction", "column"}, {"children", QJsonArray{top, QJsonObject{{"type", "spacer"}, {"mode", "stretch"}}, bottom}}};
    }

    void ThemeManager::loadThemesFromFolder(const QString& folder)
    {
        QDir directory(folder);
        for (const QString& name : directory.entryList({"*.json"}, QDir::Files))
        {
            PlayerTheme theme;
            if (!parseThemeFile(directory.filePath(name), theme)) continue;
            bool duplicate = false;
            for (const PlayerTheme& existing : m_themes)
                if (existing.id == theme.id) { duplicate = true; break; }
            if (!duplicate) m_themes.push_back(theme);
        }
    }

    bool ThemeManager::validateThemeFile(const QString& path, QString& error) const
    {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) { error = "Could not open the file."; return false; }
        QJsonParseError parseError;
        QJsonDocument::fromJson(file.readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError) { error = "Invalid JSON: " + parseError.errorString(); return false; }
        PlayerTheme theme;
        if (!parseThemeFile(path, theme)) { error = "A theme needs id, displayName, and a valid controlLayout."; return false; }
        for (const PlayerTheme& existing : m_themes)
            if (existing.id == theme.id) { error = "A theme with id \"" + theme.id + "\" already exists."; return false; }
        return true;
    }

    void ThemeManager::setActiveThemeById(const QString& id)
    {
        for (int index = 0; index < static_cast<int>(m_themes.size()); ++index)
            if (m_themes[index].id == id) { m_activeIndex = index; return; }
    }

    void ThemeManager::reloadThemes()
    {
        const QString activeId = m_themes.empty() ? QString() : m_themes[m_activeIndex].id;
        m_themes.clear();
        m_activeIndex = 0;
        loadThemesFromFolder(QDir(QCoreApplication::applicationDirPath()).filePath("assets/themes"));
        QDir().mkpath(getCustomThemesFolder());
        loadThemesFromFolder(getCustomThemesFolder());
        if (m_themes.empty()) m_themes.push_back(PlayerTheme{"standard", "Standard (Default)"});
        setActiveThemeById(activeId);
    }
}
