#pragma once
<<<<<<< HEAD
=======
#include <QColor>
>>>>>>> private/main
#include <QSlider>

namespace SumPlayer
{
    class ClickableSlider : public QSlider
    {
        Q_OBJECT
    public:
        explicit ClickableSlider(Qt::Orientation orientation, QWidget* parent = nullptr);
<<<<<<< HEAD

    protected:
        void mousePressEvent(QMouseEvent* event) override;
    };
}
=======
        void setProgressAppearance(const QColor& track, const QColor& watched,
                                   const QColor& thumb, int thickness,
                                   int hoverThickness, int thumbSize,
                                   bool thumbOnHover = true);

    protected:
        void paintEvent(QPaintEvent* event) override;
        void mousePressEvent(QMouseEvent* event) override;
        void enterEvent(QEnterEvent* event) override;
        void leaveEvent(QEvent* event) override;

    private:
        QColor m_trackColor;
        QColor m_watchedColor;
        QColor m_thumbColor;
        int m_thickness = 4;
        int m_hoverThickness = 6;
        int m_thumbSize = 12;
        bool m_thumbOnHover = true;
        bool m_hovered = false;
    };
}
>>>>>>> private/main
