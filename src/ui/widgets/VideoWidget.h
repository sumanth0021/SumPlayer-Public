#pragma once

#include <QWidget>
#include <QImage>
#include <QMutex>
<<<<<<< HEAD
=======
#include <cstdint>
#include <memory>
#include <vector>
>>>>>>> private/main

namespace SumPlayer
{

enum class AspectRatioMode
{
    Fit,        
    Fill,      
    Ratio_16_9,
    Ratio_4_3,
    Ratio_1_1,
    Ratio_2_35_1
};

class VideoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VideoWidget(QWidget* parent = nullptr);
    ~VideoWidget();

<<<<<<< HEAD
    void displayFrame(const uint8_t* data, int width, int height, int linesize);
    void setAspectRatioMode(AspectRatioMode mode);
    AspectRatioMode getAspectRatioMode() const;
=======
    void displayFrame(std::vector<uint8_t>&& data, int width, int height,
                      int linesize, double displayAspectRatio,
                      double displayRotationDegrees);
    void setAspectRatioMode(AspectRatioMode mode);
    AspectRatioMode getAspectRatioMode() const;
    QRect visibleVideoRect();
>>>>>>> private/main

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QImage m_currentFrame;
<<<<<<< HEAD
=======
    std::shared_ptr<std::vector<uint8_t>> m_frameBuffer;
    double m_displayAspectRatio = 0.0;
    double m_displayRotationDegrees = 0.0;
>>>>>>> private/main
    QMutex m_frameMutex;
    AspectRatioMode m_aspectMode;
};

<<<<<<< HEAD
}
=======
}
>>>>>>> private/main
