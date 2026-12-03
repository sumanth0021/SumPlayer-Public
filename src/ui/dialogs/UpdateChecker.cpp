#include "UpdateChecker.h"

#include <QApplication>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QNetworkReply>
#include <QProgressDialog>
#include <QPushButton>
#include <QSettings>
#include <QTemporaryFile>
#include <QVersionNumber>
#include <QtCore/qt_windows.h>
#include <appmodel.h>
#include <shellapi.h>
#include <softpub.h>
#include <wintrust.h>

namespace
{
    const QString repository = "Samekn/SameknPlayer";
    const QString installerName = "SameknPlayerSetup.exe";

    QByteArray trustedSigner(const std::wstring& path, HANDLE handle = nullptr)
    {
        WINTRUST_FILE_INFO file{};
        file.cbStruct = sizeof(file);
        file.pcwszFilePath = path.c_str();
        file.hFile = handle;
        WINTRUST_DATA trust{};
        trust.cbStruct = sizeof(trust);
        trust.dwUIChoice = WTD_UI_NONE;
        trust.fdwRevocationChecks = WTD_REVOKE_WHOLECHAIN;
        trust.dwUnionChoice = WTD_CHOICE_FILE;
        trust.pFile = &file;
        trust.dwStateAction = WTD_STATEACTION_VERIFY;
        GUID policy = WINTRUST_ACTION_GENERIC_VERIFY_V2;
        QByteArray certificate;
        if (WinVerifyTrust(nullptr, &policy, &trust) == ERROR_SUCCESS)
        {
            auto* data = WTHelperProvDataFromStateData(trust.hWVTStateData);
            auto* signer = data ? WTHelperGetProvSignerFromChain(data, 0, FALSE, 0) : nullptr;
            auto* leaf = signer ? WTHelperGetProvCertFromChain(signer, 0) : nullptr;
            if (leaf && leaf->pCert)
                certificate = QByteArray(reinterpret_cast<const char*>(leaf->pCert->pbCertEncoded),
                                         leaf->pCert->cbCertEncoded);
        }
        trust.dwStateAction = WTD_STATEACTION_CLOSE;
        WinVerifyTrust(nullptr, &policy, &trust);
        return certificate;
    }

    QString launchVerified(const QString& filename, QWidget* parent)
    {
        const auto path = QDir::toNativeSeparators(filename).toStdWString();
        HANDLE lock = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                                  OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (lock == INVALID_HANDLE_VALUE)
            return "Could not open the downloaded installer for verification.";

        const auto publisher = trustedSigner(QDir::toNativeSeparators(
            QApplication::applicationFilePath()).toStdWString());
        QString error;
        if (publisher.isEmpty() || trustedSigner(path, lock) != publisher)
            error = "Windows could not verify that this installer and Samekn Player were signed by the same trusted publisher.";
        else
        {
            SHELLEXECUTEINFOW launch{};
            launch.cbSize = sizeof(launch);
            launch.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
            launch.hwnd = reinterpret_cast<HWND>(parent->winId());
            launch.lpVerb = L"runas";
            launch.lpFile = path.c_str();
            launch.nShow = SW_SHOWNORMAL;
            if (!ShellExecuteExW(&launch))
                error = GetLastError() == ERROR_CANCELLED ? "Installation canceled." : "Windows could not start the installer.";
        }
        CloseHandle(lock);
        return error;
    }

    QNetworkRequest requestFor(const QUrl& url)
    {
        QNetworkRequest request(url);
        request.setRawHeader("User-Agent", "SameknPlayer/" + QApplication::applicationVersion().toLatin1());
        request.setTransferTimeout(30000);
        return request;
    }
}

namespace SameknPlayer
{
    UpdateChecker::UpdateChecker(QWidget* window) : QObject(window), m_window(window) {}

    bool UpdateChecker::isMSIXPackaged()
    {
        UINT32 length = 0;
        return GetCurrentPackageFullName(&length, nullptr) == ERROR_INSUFFICIENT_BUFFER;
    }

    bool UpdateChecker::automatic() { return QSettings().value("updates/automatic", true).toBool(); }
    void UpdateChecker::setAutomatic(bool enabled) { QSettings().setValue("updates/automatic", enabled); }

    void UpdateChecker::check(bool manual)
    {
        if (isMSIXPackaged()) return;
        m_manual = manual || (m_busy && m_manual);
        if (m_busy) return;
        m_busy = true;
        auto* reply = m_network.get(requestFor(QUrl("https://api.github.com/repos/" + repository + "/releases/latest")));
        connect(reply, &QNetworkReply::finished, this, [this, reply] {
            reply->deleteLater();
            auto finish = [this](const QString& message) {
                if (m_manual) QMessageBox::information(m_window, "Samekn Player updates", message);
                m_busy = false;
            };
            if (reply->error() != QNetworkReply::NoError)
                return finish(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 404
                    ? "No public release was found." : "Update check failed. " + reply->errorString());
            if (!m_manual && !automatic()) return finish({});
            const auto release = QJsonDocument::fromJson(reply->readAll()).object();
            const QString tag = release.value("tag_name").toString();
            const QString version = tag.startsWith('v') ? tag.mid(1) : tag;
            qsizetype end = 0;
            const auto latest = QVersionNumber::fromString(version, &end);
            if (latest.isNull() || end != version.size() || release.value("draft").toBool(true)
                || release.value("prerelease").toBool(true))
                return finish("GitHub did not return a valid stable release.");
            const QString installed = QApplication::applicationVersion();
            if (latest.normalized() <= QVersionNumber::fromString(installed).normalized())
                return finish("Samekn Player " + installed + " is up to date.");

            const QUrl expected("https://github.com/" + repository + "/releases/download/" + tag + "/" + installerName);
            for (const auto& item : release.value("assets").toArray())
            {
                const auto asset = item.toObject();
                const qint64 size = asset.value("size").toInteger();
                if (asset.value("name").toString() != installerName || size <= 0 ||
                    QUrl(asset.value("browser_download_url").toString()) != expected) continue;

                QMessageBox prompt(m_window);
                prompt.setWindowTitle("Samekn Player");
                prompt.setTextFormat(Qt::PlainText);
                prompt.setStyleSheet("QMessageBox {background:#191919;} QLabel {color:white;} QPushButton {padding:6px 14px;}");
                prompt.setText("Update available");
                QString details = "Installed version   " + installed + "\nLatest version       " + version;
                const auto notes = release.value("body").toString().trimmed();
                if (!notes.isEmpty()) details += "\n\nWhat's new\n" + notes.left(2000);
                prompt.setInformativeText(details);
                auto* later = prompt.addButton("Later", QMessageBox::RejectRole);
                auto* install = prompt.addButton("Update now", QMessageBox::AcceptRole);
                prompt.setDefaultButton(later);
                prompt.exec();
                if (prompt.clickedButton() == install) download(expected, size);
                else m_busy = false;
                return;
            }
            finish("This release has no Samekn Player Windows installer.");
        });
    }

    void UpdateChecker::download(const QUrl& url, qint64 size)
    {
        auto* file = new QTemporaryFile(QDir::tempPath() + "/SameknPlayerSetup-XXXXXX.exe", this);
        if (!file->open())
        {
            file->deleteLater();
            QMessageBox::warning(m_window, "Update failed", "Could not create a temporary installer file.");
            m_busy = false;
            return;
        }
        auto* progress = new QProgressDialog("Downloading Samekn Player...", "Cancel", 0, 100, m_window);
        progress->setWindowTitle("Samekn Player update");
        progress->setAutoClose(false);
        progress->setAutoReset(false);
        progress->show();
        auto* reply = m_network.get(requestFor(url));
        reply->setReadBufferSize(256 * 1024);
        connect(progress, &QProgressDialog::canceled, reply, &QNetworkReply::abort);
        auto writeChunk = [reply, file, size, progress] {
            const QByteArray chunk = reply->readAll();
            if (chunk.size() > size - file->pos() || file->write(chunk) != chunk.size())
                return false;
            progress->setValue(int(100.0 * file->pos() / size));
            return true;
        };
        connect(reply, &QNetworkReply::readyRead, this, [reply, writeChunk] {
            if (!writeChunk()) reply->abort();
        });
        connect(reply, &QNetworkReply::finished, this, [=] {
            reply->deleteLater();
            progress->hide();
            progress->deleteLater();
            file->deleteLater();
            QString error;
            if (progress->wasCanceled()) { m_busy = false; return; }
            if (reply->error() != QNetworkReply::NoError) error = "Download failed. " + reply->errorString();
            else if (!writeChunk() || file->pos() != size || !file->flush())
                error = "The installer download is incomplete.";
            else
            {
                const auto path = file->fileName();
                // QTemporaryFile can retain its native handle after close on Windows.
                file->setAutoRemove(false);
                delete file;
                error = launchVerified(path, m_window);
                if (error.isEmpty()) { m_window->close(); return; }
                QFile::remove(path);
            }
            QMessageBox::warning(m_window, "Samekn Player update", error);
            m_busy = false;
        });
    }
}
