#include "ui/screens/SettingsScreen.h"
<<<<<<< HEAD
#include "core/app/AppSettings.h"

#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace SumPlayer
{
    SettingsScreen::SettingsScreen(AppSettings* settings, QWidget* parent)
        : QWidget(parent)
        , m_settings(settings)
    {
        setStyleSheet("background-color: #111111;");

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(40, 25, 40, 25);
=======
#include "ui/dialogs/UpdateChecker.h"
#include <QTimer>
#include "core/app/AppSettings.h"
#include "core/app/ThemeManager.h"
#include "core/app/PlayerTheme.h"

#include <QPushButton>
#include <QCheckBox>
#include <QSlider>
#include <QSignalBlocker>
#include <QScrollArea>
#include <QScrollBar>
#include <QWheelEvent>
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>

namespace SumPlayer
{
    class ThemeScrollArea final : public QScrollArea
    {
    public:
        using QScrollArea::QScrollArea;
    protected:
        void wheelEvent(QWheelEvent* event) override
        {
            QScrollBar* bar = horizontalScrollBar();
            const int delta = event->angleDelta().x() != 0
                ? event->angleDelta().x() : event->angleDelta().y();
            if (bar->maximum() > bar->minimum() && delta != 0)
            {
                bar->setValue(bar->value() - delta);
                event->accept();
                return;
            }
            event->ignore();
        }
    };

    SettingsScreen::SettingsScreen(AppSettings* settings, ThemeManager* themeManager, QWidget* parent)
        : QWidget(parent)
        , m_settings(settings)
        , m_themeManager(themeManager)
    {
        setStyleSheet("SettingsScreen { background-color: #111111; }");

        QVBoxLayout* mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(0, 0, 0, 0);
        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setStyleSheet("QScrollArea { background: #111111; border: none; }");
        auto* page = new QWidget(scroll);
        page->setStyleSheet("background: #111111;");
        auto* pageLayout = new QVBoxLayout(page);
        pageLayout->setContentsMargins(40, 28, 40, 36);
        pageLayout->setSpacing(0);
        auto* content = new QWidget(page);
        content->setMaximumWidth(780);
        content->setStyleSheet("background: transparent;");
        auto* contentLayout = new QVBoxLayout(content);
        contentLayout->setContentsMargins(0, 0, 0, 0);
        contentLayout->setSpacing(0);
        pageLayout->addWidget(content, 0, Qt::AlignHCenter | Qt::AlignTop);
        pageLayout->addStretch();
        scroll->setWidget(page);
        mainLayout->addWidget(scroll);
>>>>>>> private/main

        QPushButton* backButton = new QPushButton("< Back to Home", this);
        backButton->setFlat(true);
        backButton->setCursor(Qt::PointingHandCursor);
<<<<<<< HEAD
        backButton->setStyleSheet("color: #999999; background: transparent; border: none; font-size: 13px; text-align: left;");
        connect(backButton, &QPushButton::clicked, this, &SettingsScreen::backRequested);

        QLabel* title = new QLabel("Settings", this);
        title->setStyleSheet("color: #ffffff; font-size: 28px; font-weight: bold;");

        QLabel* fontScaleTitle = new QLabel("Subtitle Text Size", this);
        fontScaleTitle->setStyleSheet("color: #ffffff; font-size: 15px; font-weight: bold;");
=======
        backButton->setStyleSheet("QPushButton { color: #a7a7ad; background: transparent; border: none; font-size: 13px; padding: 8px 0; text-align: left; } QPushButton:hover { color: white; }");
        connect(backButton, &QPushButton::clicked, this, &SettingsScreen::backRequested);

        QLabel* title = new QLabel("Settings", this);
        title->setStyleSheet("color: #f5f5f6; font-size: 32px; font-weight: 700; background: transparent;");
        auto* subtitle = new QLabel("Personalize your playback experience.", this);
        subtitle->setStyleSheet("color: #93939b; font-size: 14px; background: transparent;");

        auto makeCard = [this](const QString& heading, const QString& description)
        {
            auto* card = new QFrame(this);
            card->setObjectName("settingsCard");
            card->setStyleSheet("QFrame#settingsCard { background: #1b1b1e; border: 1px solid #303034; border-radius: 14px; }");
            auto* layout = new QVBoxLayout(card);
            layout->setContentsMargins(24, 21, 24, 24);
            layout->setSpacing(8);
            auto* headingLabel = new QLabel(heading, card);
            headingLabel->setStyleSheet("color: #f5f5f6; font-size: 18px; font-weight: 700; background: transparent; border: none;");
            auto* descriptionLabel = new QLabel(description, card);
            descriptionLabel->setWordWrap(true);
            descriptionLabel->setStyleSheet("color: #93939b; font-size: 13px; background: transparent; border: none;");
            layout->addWidget(headingLabel);
            layout->addWidget(descriptionLabel);
            layout->addSpacing(12);
            return card;
        };
        auto* playbackCard = makeCard("Playback", "Set your preferred subtitle size and starting volume.");
        auto* playbackLayout = qobject_cast<QVBoxLayout*>(playbackCard->layout());
        auto* appearanceCard = makeCard("Appearance", "Choose the player controls that suit you.");
        auto* appearanceLayout = qobject_cast<QVBoxLayout*>(appearanceCard->layout());
        auto* generalCard = makeCard("General", "Choose how playback starts.");
        auto* generalLayout = qobject_cast<QVBoxLayout*>(generalCard->layout());

        QLabel* fontScaleTitle = new QLabel("Subtitle Text Size", this);
        fontScaleTitle->setStyleSheet("color: #e9e9ec; font-size: 14px; font-weight: 600; background: transparent; border: none;");
>>>>>>> private/main

        QHBoxLayout* fontScaleRow = new QHBoxLayout();
        m_fontScaleSlider = new QSlider(Qt::Horizontal, this);
        m_fontScaleSlider->setRange(50, 200);
        m_fontScaleSlider->setValue((int)(settings->getSubtitleFontScale() * 100));
        m_fontScaleSlider->setStyleSheet(
<<<<<<< HEAD
            "QSlider::groove:horizontal { height: 4px; background: #444444; border-radius: 2px; }"
            "QSlider::handle:horizontal { width: 14px; height: 14px; margin: -5px 0; background: #ffffff; border-radius: 7px; }"
            "QSlider::sub-page:horizontal { background: #6a6a6a; border-radius: 2px; }"
        );

        m_fontScaleLabel = new QLabel(QString::number(settings->getSubtitleFontScale(), 'f', 2) + "x", this);
        m_fontScaleLabel->setStyleSheet("color: #aaaaaa; font-size: 13px;");
        m_fontScaleLabel->setFixedWidth(50);
=======
            "QSlider { background: transparent; min-height: 24px; }"
            "QSlider::groove:horizontal { height: 5px; background: #414147; border-radius: 2px; }"
            "QSlider::handle:horizontal { width: 14px; height: 14px; margin: -5px 0; background: #f5f5f6; border-radius: 7px; }"
            "QSlider::sub-page:horizontal { background: #b3b3ba; border-radius: 2px; }"
        );

        m_fontScaleLabel = new QLabel(QString::number(settings->getSubtitleFontScale(), 'f', 2) + "x", this);
        m_fontScaleLabel->setStyleSheet("color: #d0d0d5; font-size: 13px; background: transparent; border: none;");
        m_fontScaleLabel->setFixedWidth(58);
        m_fontScaleLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
>>>>>>> private/main

        fontScaleRow->addWidget(m_fontScaleSlider);
        fontScaleRow->addWidget(m_fontScaleLabel);

        connect(m_fontScaleSlider, &QSlider::valueChanged, this, &SettingsScreen::onFontScaleChanged);

        QLabel* volumeTitle = new QLabel("Default Volume", this);
<<<<<<< HEAD
        volumeTitle->setStyleSheet("color: #ffffff; font-size: 15px; font-weight: bold; margin-top: 20px;");
=======
        volumeTitle->setStyleSheet("color: #e9e9ec; font-size: 14px; font-weight: 600; background: transparent; border: none;");
>>>>>>> private/main

        QHBoxLayout* volumeRow = new QHBoxLayout();
        m_volumeSlider = new QSlider(Qt::Horizontal, this);
        m_volumeSlider->setRange(0, 400);
        m_volumeSlider->setValue(settings->getDefaultVolume());
<<<<<<< HEAD
        m_volumeSlider->setStyleSheet(
            "QSlider::groove:horizontal { height: 4px; background: #444444; border-radius: 2px; }"
            "QSlider::handle:horizontal { width: 14px; height: 14px; margin: -5px 0; background: #ffffff; border-radius: 7px; }"
            "QSlider::sub-page:horizontal { background: #6a6a6a; border-radius: 2px; }"
        );

        m_volumeLabel = new QLabel(QString::number(settings->getDefaultVolume() * 100 / 200) + "%", this);
        m_volumeLabel->setStyleSheet("color: #aaaaaa; font-size: 13px;");
        m_volumeLabel->setFixedWidth(50);
=======
        m_volumeSlider->setStyleSheet(m_fontScaleSlider->styleSheet());

        m_volumeLabel = new QLabel(QString::number(settings->getDefaultVolume() * 100 / 200) + "%", this);
        m_volumeLabel->setStyleSheet("color: #d0d0d5; font-size: 13px; background: transparent; border: none;");
        m_volumeLabel->setFixedWidth(58);
        m_volumeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
>>>>>>> private/main

        volumeRow->addWidget(m_volumeSlider);
        volumeRow->addWidget(m_volumeLabel);

        connect(m_volumeSlider, &QSlider::valueChanged, this, &SettingsScreen::onVolumeChanged);

<<<<<<< HEAD
        mainLayout->addWidget(backButton, 0, Qt::AlignLeft);
        mainLayout->addSpacing(10);
        mainLayout->addWidget(title);
        mainLayout->addSpacing(30);
        mainLayout->addWidget(fontScaleTitle);
        mainLayout->addLayout(fontScaleRow);
        mainLayout->addWidget(volumeTitle);
        mainLayout->addLayout(volumeRow);
        mainLayout->addStretch();
=======
        // --- Player Theme picker ---
        QLabel* themeTitle = new QLabel("Player Theme", this);
        themeTitle->setStyleSheet("color: #e9e9ec; font-size: 14px; font-weight: 600; background: transparent; border: none;");

        m_themeRow = new QHBoxLayout();
        m_themeRow->setSpacing(10);
        rebuildThemeButtonRow();

        QPushButton* loadCustomButton = new QPushButton("+   Import custom theme", this);
        loadCustomButton->setCursor(Qt::PointingHandCursor);
        loadCustomButton->setToolTip("Choose a JSON theme file to add it to SumPlayer");
        loadCustomButton->setMinimumWidth(230);
        loadCustomButton->setFixedHeight(42);
        loadCustomButton->setStyleSheet(
            "QPushButton {"
            "  background: rgba(255,255,255,8);"
            "  color: #d7d7d7;"
            "  border: 1px dashed rgba(255,255,255,85);"
            "  border-radius: 9px;"
            "  padding: 0 18px;"
            "  font-size: 13px;"
            "  font-weight: 600;"
            "  text-align: left;"
            "}"
            "QPushButton:hover {"
            "  background: rgba(255,255,255,18);"
            "  color: #ffffff;"
            "  border-color: rgba(255,255,255,170);"
            "}"
            "QPushButton:pressed { background: rgba(255,255,255,28); }"
            "QPushButton:focus { border: 1px solid #ffffff; }"
        );
        connect(loadCustomButton, &QPushButton::clicked, this, &SettingsScreen::onLoadCustomThemeClicked);

        fontScaleRow->insertWidget(0, fontScaleTitle, 0);
        fontScaleTitle->setMinimumWidth(160);
        playbackLayout->addLayout(fontScaleRow);
        playbackLayout->addSpacing(12);
        volumeRow->insertWidget(0, volumeTitle, 0);
        volumeTitle->setMinimumWidth(160);
        playbackLayout->addLayout(volumeRow);
        appearanceLayout->addWidget(themeTitle);
        auto* themeScroll = new ThemeScrollArea(appearanceCard);
        themeScroll->setWidgetResizable(true);
        themeScroll->setFrameShape(QFrame::NoFrame);
        themeScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        themeScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        themeScroll->setFixedHeight(52);
        themeScroll->setStyleSheet("QScrollArea { background: transparent; border: none; }");
        auto* themeContainer = new QWidget(themeScroll);
        themeContainer->setStyleSheet("background: transparent; border: none;");
        themeContainer->setLayout(m_themeRow);
        m_themeRow->setContentsMargins(0, 0, 0, 0);
        themeScroll->setWidget(themeContainer);
        appearanceLayout->addWidget(themeScroll);
        appearanceLayout->addSpacing(6);
        appearanceLayout->addWidget(loadCustomButton, 0, Qt::AlignLeft);

        auto addOption = [generalCard, generalLayout](const QString& titleText,
                                                       const QString& detail, bool checked)
        {
            auto* row = new QWidget(generalCard);
            row->setStyleSheet("background: transparent; border: none;");
            auto* rowLayout = new QHBoxLayout(row);
            rowLayout->setContentsMargins(0, 6, 0, 6);
            auto* textLayout = new QVBoxLayout();
            textLayout->setSpacing(3);
            auto* titleLabel = new QLabel(titleText, row);
            titleLabel->setStyleSheet("color: #f5f5f6; font-size: 14px; font-weight: 600; background: transparent;");
            auto* detailLabel = new QLabel(detail, row);
            detailLabel->setWordWrap(true);
            detailLabel->setStyleSheet("color: #a5a5ab; font-size: 12px; background: transparent;");
            textLayout->addWidget(titleLabel);
            textLayout->addWidget(detailLabel);
            auto* toggle = new QCheckBox(row);
            toggle->setAccessibleName(titleText);
            toggle->setCursor(Qt::PointingHandCursor);
            toggle->setChecked(checked);
            toggle->setStyleSheet(
                "QCheckBox { background: transparent; spacing: 0; }"
                "QCheckBox::indicator { width: 40px; height: 22px; border-radius: 11px; background: #48484d; border: 1px solid #686870; }"
                "QCheckBox::indicator:checked { background: #e6e6e6; border: 1px solid #ffffff; }"
                "QCheckBox::indicator:hover { border: 1px solid #ffffff; }");
            rowLayout->addLayout(textLayout, 1);
            rowLayout->addWidget(toggle);
            generalLayout->addWidget(row);
            return toggle;
        };
        auto* resume = addOption("Resume Playback", "Continue from where you left off.", settings->resumePlayback());
        connect(resume, &QCheckBox::toggled, this, [this](bool enabled) { m_settings->setResumePlayback(enabled); });
        auto* divider = new QFrame(generalCard);
        divider->setFrameShape(QFrame::HLine);
        divider->setStyleSheet("color: #37373c; background: #37373c; border: none; max-height: 1px;");
        generalLayout->addWidget(divider);
        auto* remember = addOption("Remember Last Video", "Reopen the last played file on launch.", settings->rememberLastVideo());
        connect(remember, &QCheckBox::toggled, this, [this](bool enabled) { m_settings->setRememberLastVideo(enabled); });

        auto* updater = new UpdateChecker(window());
        auto* automatic = addOption("Automatically check for updates", "Check GitHub when SUM PLAYER starts.", UpdateChecker::automatic());
        connect(automatic, &QCheckBox::toggled, updater, &UpdateChecker::setAutomatic);
        auto* check = new QPushButton("Check for updates", generalCard);
        check->setStyleSheet(loadCustomButton->styleSheet());
        generalLayout->addWidget(check, 0, Qt::AlignLeft);
        connect(check, &QPushButton::clicked, updater, [updater] { updater->check(true); });
        QTimer::singleShot(1500, updater, [updater] {
            if (UpdateChecker::automatic()) updater->check(false);
        });

        contentLayout->addWidget(backButton, 0, Qt::AlignLeft);
        contentLayout->addSpacing(14);
        contentLayout->addWidget(title);
        contentLayout->addSpacing(4);
        contentLayout->addWidget(subtitle);
        contentLayout->addSpacing(28);
        contentLayout->addWidget(playbackCard);
        contentLayout->addSpacing(16);
        contentLayout->addWidget(appearanceCard);
        contentLayout->addSpacing(16);
        contentLayout->addWidget(generalCard);
    }

    void SettingsScreen::setSubtitleFontScale(double scale)
    {
        const QSignalBlocker blocker(m_fontScaleSlider);
        m_fontScaleSlider->setValue(qRound(scale * 100));
        m_fontScaleLabel->setText(QString::number(scale, 'f', 2) + "x");
>>>>>>> private/main
    }

    void SettingsScreen::onFontScaleChanged(int sliderValue)
    {
        double scale = sliderValue / 100.0;
        m_fontScaleLabel->setText(QString::number(scale, 'f', 2) + "x");
        m_settings->setSubtitleFontScale(scale);
        emit subtitleFontScaleChanged(scale);
    }

    void SettingsScreen::onVolumeChanged(int sliderValue)
    {
        int percent = sliderValue * 100 / 200;
        m_volumeLabel->setText(QString::number(percent) + "%");
        m_settings->setDefaultVolume(sliderValue);
        emit defaultVolumeChanged(sliderValue);
    }
<<<<<<< HEAD
=======

    void SettingsScreen::onThemeButtonClicked(const QString& themeId)
    {
        emit themeSelected(themeId);
        refreshThemeButtonStyles();
    }

    void SettingsScreen::rebuildThemeButtonRow()
    {
        // Clear any existing buttons/layout items first (needed when this is
        // called again after a custom theme is added).
        QLayoutItem* item;
        while ((item = m_themeRow->takeAt(0)) != nullptr)
        {
            if (item->widget()) item->widget()->deleteLater();
            delete item;
        }
        m_themeButtons.clear();
        m_themeButtonIds.clear();

        for (const PlayerTheme& theme : m_themeManager->getThemes())
        {
            QPushButton* btn = new QPushButton(theme.displayName, this);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setFixedHeight(36);

            m_themeButtons.push_back(btn);
            m_themeButtonIds.push_back(theme.id);

            QString id = theme.id;
            connect(btn, &QPushButton::clicked, this, [this, id]()
            {
                onThemeButtonClicked(id);
            });

            m_themeRow->addWidget(btn);
        }
        m_themeRow->addStretch();

        refreshThemeButtonStyles();
    }

    void SettingsScreen::refreshThemeButtonStyles()
    {
        QString activeId = QString::fromStdString(m_settings->getThemeId());

        static const QString kInactiveStyle =
            "QPushButton {"
            "  background: rgba(255,255,255,15);"
            "  color: #cccccc;"
            "  border: 1px solid rgba(255,255,255,25);"
            "  border-radius: 8px;"
            "  padding: 0 14px;"
            "  font-size: 13px;"
            "}"
            "QPushButton:hover { background: rgba(255,255,255,30); }";

        static const QString kActiveStyle =
            "QPushButton {"
            "  background: #ffffff;"
            "  color: #111111;"
            "  border: 1px solid #ffffff;"
            "  border-radius: 8px;"
            "  padding: 0 14px;"
            "  font-size: 13px;"
            "  font-weight: bold;"
            "}";

        for (size_t i = 0; i < m_themeButtons.size(); i++)
        {
            bool isActive = (m_themeButtonIds[i] == activeId);
            m_themeButtons[i]->setStyleSheet(isActive ? kActiveStyle : kInactiveStyle);
        }
    }

    void SettingsScreen::onLoadCustomThemeClicked()
    {
        QString filePath = QFileDialog::getOpenFileName(
            this,
            "Load Custom Theme",
            QString(),
            "Theme Files (*.json)"
        );

        if (filePath.isEmpty())
            return;

        QString errorMessage;
        if (!m_themeManager->validateThemeFile(filePath, errorMessage))
        {
            QMessageBox::warning(this, "Invalid Theme File", errorMessage);
            return;
        }

        // Re-read just the id, to name the copied file predictably.
        QFile srcFile(filePath);
        srcFile.open(QIODevice::ReadOnly);
        QJsonObject obj = QJsonDocument::fromJson(srcFile.readAll()).object();
        srcFile.close();

        QString themeId = obj.value("id").toString();
        QString destPath = ThemeManager::getCustomThemesFolder() + "/" + themeId + ".json";

        if (!QFile::copy(filePath, destPath))
        {
            QMessageBox::warning(this, "Load Failed", "Could not copy the theme file into the app's theme folder.");
            return;
        }

        m_themeManager->reloadThemes();
        rebuildThemeButtonRow();

        QMessageBox::information(this, "Theme Added",
            "\"" + obj.value("displayName").toString() + "\" was added. Select it above to apply it.");
    }
>>>>>>> private/main
}
