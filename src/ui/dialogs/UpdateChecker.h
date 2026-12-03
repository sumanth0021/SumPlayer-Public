#pragma once
#include <QNetworkAccessManager>

class QWidget;
namespace SameknPlayer
{
    class UpdateChecker final : public QObject
    {
    public:
        explicit UpdateChecker(QWidget* window);
        static bool isMSIXPackaged();
        void check(bool manual);
        static bool automatic();
        static void setAutomatic(bool enabled);
    private:
        void download(const QUrl& url, qint64 size);
        QWidget* m_window;
        QNetworkAccessManager m_network;
        bool m_busy = false;
        bool m_manual = false;
    };
}
