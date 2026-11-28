#pragma once
#include <QFrame>
#include <QPixmap>

namespace SumPlayer{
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
<<<<<<< HEAD
            void mouseDoubleClickEvent(QMouseEvent* event) override;

        private:
            void showContextMenu();
    };
}
=======
            void mouseReleaseEvent(QMouseEvent* event) override;
            void paintEvent(QPaintEvent* event) override;

        private:
            void showContextMenu();
            QString m_displayName;
            QPixmap m_thumbnail;
    };
}
>>>>>>> private/main
