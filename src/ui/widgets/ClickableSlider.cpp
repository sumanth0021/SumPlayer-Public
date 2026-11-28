#include "ui/widgets/ClickableSlider.h"
#include <QMouseEvent>
<<<<<<< HEAD
=======
#include <QLinearGradient>
#include <QPainter>
>>>>>>> private/main
#include <QStyle>
#include <QStyleOptionSlider>

namespace SumPlayer
{
    ClickableSlider::ClickableSlider(Qt::Orientation orientation, QWidget* parent)
        : QSlider(orientation, parent)
<<<<<<< HEAD
    {}
=======
        , m_trackColor(255, 255, 255, 48)
        , m_watchedColor("#ff375f")
        , m_thumbColor(Qt::white)
    {
        setMouseTracking(true);
        setMinimumHeight(22);
        setStyleSheet("QSlider { background: transparent; border: none; }");
    }

    void ClickableSlider::setProgressAppearance(
        const QColor& track, const QColor& watched, const QColor& thumb,
        int thickness, int hoverThickness, int thumbSize, bool thumbOnHover)
    {
        m_trackColor = track;
        m_watchedColor = watched;
        m_thumbColor = thumb;
        m_thickness = qMax(1, thickness);
        m_hoverThickness = qMax(m_thickness, hoverThickness);
        m_thumbSize = qMax(4, thumbSize);
        m_thumbOnHover = thumbOnHover;
        update();
    }

    void ClickableSlider::paintEvent(QPaintEvent* event)
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        const int inset = m_thumbSize / 2;
        const qreal left = inset;
        const qreal right = qMax(left, qreal(width() - inset));
        const qreal available = right - left;
        const qreal fraction = maximum() > minimum()
            ? qBound(0.0, (qreal)(sliderPosition() - minimum()) /
                              (maximum() - minimum()), 1.0)
            : 0.0;
        const bool reverse = layoutDirection() == Qt::RightToLeft;
        const qreal progressX = reverse
            ? right - available * fraction
            : left + available * fraction;
        const qreal centerY = height() / 2.0;
        const qreal barHeight = m_hovered || isSliderDown()
            ? m_hoverThickness : m_thickness;

        painter.setPen(Qt::NoPen);
        const QRectF trackRect(left, centerY - barHeight / 2.0,
                               available, barHeight);
        QLinearGradient trackGradient(trackRect.topLeft(), trackRect.bottomLeft());
        QColor trackTop = m_trackColor.lighter(165);
        trackGradient.setColorAt(0.0, trackTop);
        trackGradient.setColorAt(0.48, m_trackColor);
        // Keep the unplayed track light and translucent so the video remains
        // visible through it instead of forming a dark line across the bar.
        trackGradient.setColorAt(1.0, m_trackColor);
        painter.setBrush(trackGradient);
        painter.drawRoundedRect(trackRect, barHeight / 2.0, barHeight / 2.0);

        // A faint top reflection gives the transparent capsule a glass edge.
        painter.setPen(QPen(QColor(255, 255, 255, 42), 0.7));
        painter.drawLine(QPointF(left + barHeight / 2.0, trackRect.top() + 0.5),
                         QPointF(right - barHeight / 2.0, trackRect.top() + 0.5));
        painter.setPen(Qt::NoPen);

        const qreal watchedLeft = reverse ? progressX : left;
        const qreal watchedWidth = reverse ? right - progressX : progressX - left;
        if (watchedWidth > 0.0)
        {
            const QRectF watchedRect(watchedLeft, centerY - barHeight / 2.0,
                                     watchedWidth, barHeight);
            QLinearGradient watchedGradient(watchedRect.topLeft(), watchedRect.bottomLeft());
            watchedGradient.setColorAt(0.0, m_watchedColor.lighter(150));
            watchedGradient.setColorAt(0.5, m_watchedColor);
            watchedGradient.setColorAt(1.0, m_watchedColor.darker(125));
            painter.setBrush(watchedGradient);
            painter.drawRoundedRect(watchedRect, barHeight / 2.0, barHeight / 2.0);
        }

        if (!m_thumbOnHover || m_hovered || isSliderDown())
        {
            painter.setBrush(QColor(m_thumbColor.red(), m_thumbColor.green(),
                                    m_thumbColor.blue(), 48));
            painter.drawEllipse(QPointF(progressX, centerY),
                                m_thumbSize * 0.82, m_thumbSize * 0.82);
            painter.setBrush(m_thumbColor);
            painter.drawEllipse(QPointF(progressX, centerY),
                                m_thumbSize / 2.0, m_thumbSize / 2.0);
            painter.setBrush(QColor(255, 255, 255, 110));
            painter.drawEllipse(QPointF(progressX - m_thumbSize * 0.12,
                                        centerY - m_thumbSize * 0.12),
                                m_thumbSize * 0.16, m_thumbSize * 0.16);
        }
    }
>>>>>>> private/main

    void ClickableSlider::mousePressEvent(QMouseEvent* event)
    {
        if (event->button() == Qt::LeftButton)
        {
            QStyleOptionSlider opt;
            initStyleOption(&opt);
<<<<<<< HEAD
            QRect handleRect = style()->subControlRect(
                QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, this);

            if (!handleRect.contains(event->pos()))
            {
                int newValue = QStyle::sliderValueFromPosition(
                    minimum(), maximum(), event->pos().x(), width());
=======
            const QRect groove = style()->subControlRect(
                QStyle::CC_Slider, &opt, QStyle::SC_SliderGroove, this);
            const int handleLength = m_thumbSize;
            const int sliderMin = groove.x();
            const int sliderMax = qMax(sliderMin,
                groove.right() - handleLength + 1);
            const int sliderPos = qBound(sliderMin,
                event->pos().x() - handleLength / 2, sliderMax);

            if (sliderMax > sliderMin)
            {
                int newValue = QStyle::sliderValueFromPosition(
                    minimum(), maximum(), sliderPos - sliderMin,
                    sliderMax - sliderMin, opt.upsideDown);
>>>>>>> private/main
                setValue(newValue);
                emit sliderMoved(newValue);
            }
        }
        QSlider::mousePressEvent(event);
    }
<<<<<<< HEAD
}
=======

    void ClickableSlider::enterEvent(QEnterEvent* event)
    {
        m_hovered = true;
        update();
        QSlider::enterEvent(event);
    }

    void ClickableSlider::leaveEvent(QEvent* event)
    {
        m_hovered = false;
        update();
        QSlider::leaveEvent(event);
    }
}
>>>>>>> private/main
