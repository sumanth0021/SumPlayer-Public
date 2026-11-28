#include "ui/widgets/VideoWidget.h"
#include <QPainter>
#include <QMutexLocker>
<<<<<<< HEAD
=======
#include <cmath>
>>>>>>> private/main

namespace SumPlayer
{

<<<<<<< HEAD
=======
namespace
{
void releaseFrameBuffer(void* data)
{
    delete static_cast<std::shared_ptr<std::vector<uint8_t>>*>(data);
}
}

>>>>>>> private/main
VideoWidget::VideoWidget(QWidget* parent)
    : QWidget(parent)
    , m_aspectMode(AspectRatioMode::Fit)
{
    setStyleSheet("background-color: #000000;");
    setAttribute(Qt::WA_OpaquePaintEvent);
}

VideoWidget::~VideoWidget()
{
}

void VideoWidget::displayFrame(
<<<<<<< HEAD
    const uint8_t* data,
    int            width,
    int            height,
    int            linesize)
{
    QMutexLocker locker(&m_frameMutex);

    m_currentFrame = QImage(data, width, height, linesize,
                            QImage::Format_RGB888).copy();
=======
    std::vector<uint8_t>&& data,
    int            width,
    int            height,
    int            linesize,
    double         displayAspectRatio,
    double         displayRotationDegrees)
{
    if (width <= 0 || height <= 0 || linesize < width * 3 ||
        data.size() < static_cast<size_t>(linesize) * static_cast<size_t>(height))
        return;

    QMutexLocker locker(&m_frameMutex);

    m_currentFrame = QImage();
    m_frameBuffer = std::make_shared<std::vector<uint8_t>>(std::move(data));
    auto* cleanupOwner = new std::shared_ptr<std::vector<uint8_t>>(m_frameBuffer);
    m_currentFrame = QImage(m_frameBuffer->data(), width, height, linesize,
                            QImage::Format_RGB888, releaseFrameBuffer, cleanupOwner);
    m_displayAspectRatio = displayAspectRatio;
    m_displayRotationDegrees = displayRotationDegrees;
>>>>>>> private/main

    update();
}

void VideoWidget::setAspectRatioMode(AspectRatioMode mode)
{
    m_aspectMode = mode;
    update();
}

AspectRatioMode VideoWidget::getAspectRatioMode() const
{
    return m_aspectMode;
}

<<<<<<< HEAD
=======
QRect VideoWidget::visibleVideoRect()
{
    QMutexLocker locker(&m_frameMutex);
    if (m_currentFrame.isNull() || width() <= 0 || height() <= 0)
        return rect();
    if (m_aspectMode == AspectRatioMode::Fill) return rect();
    const bool quarterTurn = std::fmod(std::abs(m_displayRotationDegrees), 180.0) > 45.0;
    const double sourceRatio = m_displayAspectRatio > 0.0 ? m_displayAspectRatio
        : double(m_currentFrame.width()) / m_currentFrame.height();
    double ratio = m_displayAspectRatio > 0.0 && quarterTurn ? 1.0 / sourceRatio : sourceRatio;
    switch (m_aspectMode)
    {
        case AspectRatioMode::Ratio_16_9: ratio = 16.0 / 9.0; break;
        case AspectRatioMode::Ratio_4_3: ratio = 4.0 / 3.0; break;
        case AspectRatioMode::Ratio_1_1: ratio = 1.0; break;
        case AspectRatioMode::Ratio_2_35_1: ratio = 2.35; break;
        default: break;
    }
    int w = width(), h = height();
    if (double(w) / h < ratio) h = int(w / ratio);
    else w = int(h * ratio);
    return QRect((width() - w) / 2, (height() - h) / 2, w, h);
}

>>>>>>> private/main
void VideoWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
<<<<<<< HEAD
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.fillRect(rect(), Qt::black);

    if (m_currentFrame.isNull())
        return;

    QMutexLocker locker(&m_frameMutex);

    QSize widgetSize = size();

    // Fit keeps the full frame visible; Fill crops a little so the screen is covered.
=======
    // Video is updated continuously; nearest-neighbor scaling avoids an
    // expensive CPU resample on every paint when decoding high-resolution media.
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);
    painter.fillRect(rect(), Qt::black);

    QMutexLocker locker(&m_frameMutex);
    if (m_currentFrame.isNull())
        return;

    QSize widgetSize = size();

    // Fit keeps the full frame visible; Fill crops a little so the screen is covered.
    const bool quarterTurn = std::fmod(std::abs(m_displayRotationDegrees), 180.0) > 45.0;
    const double sourceRatio = m_displayAspectRatio > 0.0
        ? m_displayAspectRatio
        : (double)m_currentFrame.width() / m_currentFrame.height();
    const double orientedRatio = quarterTurn ? 1.0 / sourceRatio : sourceRatio;
>>>>>>> private/main
    double targetRatio;
    bool expanding = false;

    switch (m_aspectMode)
    {
        case AspectRatioMode::Fill:
<<<<<<< HEAD
            targetRatio = (double)m_currentFrame.width() / m_currentFrame.height();
=======
            targetRatio = m_displayAspectRatio > 0.0
                ? orientedRatio
                : (double)m_currentFrame.width() / m_currentFrame.height();
>>>>>>> private/main
            expanding = true;
            break;
        case AspectRatioMode::Ratio_16_9:
            targetRatio = 16.0 / 9.0;
            break;
        case AspectRatioMode::Ratio_4_3:
            targetRatio = 4.0 / 3.0;
            break;
        case AspectRatioMode::Ratio_1_1:
            targetRatio = 1.0;
            break;
        case AspectRatioMode::Ratio_2_35_1:
            targetRatio = 2.35;
            break;
        case AspectRatioMode::Fit:
        default:
<<<<<<< HEAD
            targetRatio = (double)m_currentFrame.width() / m_currentFrame.height();
=======
            targetRatio = m_displayAspectRatio > 0.0
                ? orientedRatio
                : (double)m_currentFrame.width() / m_currentFrame.height();
>>>>>>> private/main
            break;
    }

    double widgetRatio = (double)widgetSize.width() / widgetSize.height();

    int destWidth, destHeight;

    bool widthIsLimiting = expanding
        ? (widgetRatio > targetRatio)
        : (widgetRatio < targetRatio);

    if (widthIsLimiting)
    {
        destWidth  = widgetSize.width();
        destHeight = (int)(destWidth / targetRatio);
    }
    else
    {
        destHeight = widgetSize.height();
        destWidth  = (int)(destHeight * targetRatio);
    }

    int x = (widgetSize.width()  - destWidth)  / 2;
    int y = (widgetSize.height() - destHeight) / 2;

    QRect targetRect(x, y, destWidth, destHeight);

    if (expanding)
    {
        // Fill can draw outside the widget on purpose, so clip it before painting.
        painter.setClipRect(rect());
    }

<<<<<<< HEAD
    painter.drawImage(targetRect, m_currentFrame);
=======
    QRect drawRect = targetRect;
    if (quarterTurn)
    {
        const QPoint center = targetRect.center();
        drawRect = QRect(center.x() - targetRect.height() / 2,
                         center.y() - targetRect.width() / 2,
                         targetRect.height(), targetRect.width());
    }

    painter.save();
    const QPointF center = rect().center();
    painter.translate(center);
    painter.rotate(m_displayRotationDegrees);
    painter.translate(-center);
    painter.drawImage(drawRect, m_currentFrame);
    painter.restore();
>>>>>>> private/main
}

}
