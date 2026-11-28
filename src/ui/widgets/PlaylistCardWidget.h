#pragma once
#include <QFrame>
<<<<<<< HEAD
=======
#include <QPixmap>
>>>>>>> private/main

class QLabel;
class QToolButton;

namespace SumPlayer
{
    class PlaylistCardWidget:public QFrame
    {
        Q_OBJECT

        public:
            public:
                    PlaylistCardWidget(const QString& name, int itemCount,
                                            const QString& dateCreated,
                                            const QString& thumbnailPath,
                                            QWidget* parent = nullptr);


        signals:
            void opened();
            void renameRequested();
            void deleteRequested();

        protected:
            void mousePressEvent(QMouseEvent* event) override;
<<<<<<< HEAD

        private:
            void showContextMenu();
            
    };
}
=======
            void paintEvent(QPaintEvent* event) override;

        private:
            void showContextMenu();
            QString m_name;
            QString m_metadata;
            QPixmap m_thumbnail;
            
    };
}
>>>>>>> private/main
