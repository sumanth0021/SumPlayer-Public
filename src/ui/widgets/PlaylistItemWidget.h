#pragma once
#include <QFrame>
#include <QPixmap>

namespace SameknPlayer{
    class PlaylistItemWidget: public QFrame
    {
        Q_OBJECT

        public:
        
        explicit PlaylistItemWidget(const QString& displayName,
                            const QString& thumbnailPath,
                            QWidget* parent = nullptr);

        signals:
            void playRequested();
            void renameRequested();
            void deleteRequested();

        protected:
            void mouseReleaseEvent(QMouseEvent* event) override;
            void paintEvent(QPaintEvent* event) override;

        private:
            void showContextMenu();
            QString m_displayName;
            QPixmap m_thumbnail;
    };
}
