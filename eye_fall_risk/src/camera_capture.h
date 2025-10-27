#pragma once

#include <QObject>
#include <QImage>
#include <QMutex>
#include <QTimer>
#include <QThread>
#include <opencv2/opencv.hpp>

/**
 * @brief Worker thread for camera capture to avoid blocking UI
 */
class CameraWorker : public QObject
{
    Q_OBJECT

public:
    explicit CameraWorker(QObject* parent = nullptr);
    ~CameraWorker();

public slots:
    void startCapture(int cameraIndex = 0);
    void stopCapture();
    void setResolution(int width, int height);
    void setFPS(double fps);

signals:
    void frameReady(const QImage& frame, qint64 timestamp);
    void errorOccurred(const QString& errorString);
    void cameraStatusChanged(bool isOpen);

private slots:
    void captureFrame();

private:
    QImage matToQImage(const cv::Mat& mat);
    void configureCameraParameters();

    cv::VideoCapture m_capture;
    QTimer* m_captureTimer;
    QMutex m_mutex;
    bool m_isCapturing;
    bool m_isReady;  // True when camera is actually producing valid frames
    int m_readyFrameCount;  // Count of valid frames needed to consider camera ready
    int m_targetWidth;
    int m_targetHeight;
    double m_targetFPS;
    int m_frameCount;
    qint64 m_lastFrameTime;
};

/**
 * @brief Robust camera capture for EyeFallRisk using threaded approach
 * 
 * Based on the working CameraManager from the original project
 */
class CameraCapture : public QObject
{
    Q_OBJECT

public:
    explicit CameraCapture(int cameraIndex = 0, QObject* parent = nullptr);
    ~CameraCapture();
    
    /**
     * @brief Opens camera and starts capture
     * @return true if camera opened successfully
     */
    bool openCamera();
    
    /**
     * @brief Closes camera and stops capture
     */
    void release();
    
    /**
     * @brief Gets current frame from camera
     * @return Current frame as cv::Mat, empty if no frame available
     */
    cv::Mat getFrame();
    
    /**
     * @brief Check if camera is active
     * @return true if camera is capturing
     */
    bool isActive() const;
    
    /**
     * @brief Sets capture resolution
     * @param width Desired width
     * @param height Desired height
     */
    void setResolution(int width, int height);

signals:
    /**
     * @brief Emitted when camera status changes
     * @param isActive true if camera is active
     */
    void cameraStatusChanged(bool isActive);
    
    /**
     * @brief Emitted when error occurs
     * @param errorString Error description
     */
    void errorOccurred(const QString& errorString);

private slots:
    void handleFrameReady(const QImage& frame, qint64 timestamp);
    void handleWorkerError(const QString& errorString);
    void handleCameraStatusChange(bool isOpen);

private:
    void initializeWorkerThread();
    void cleanup();

    QThread* m_workerThread;        ///< Worker thread for capture
    CameraWorker* m_worker;         ///< Worker object
    mutable QMutex m_frameMutex;    ///< Mutex for frame access
    cv::Mat m_currentFrame;         ///< Current frame as cv::Mat
    QImage m_currentQImage;         ///< Current frame as QImage
    qint64 m_lastFrameTimestamp;    ///< Last frame timestamp
    bool m_isActive;                ///< Camera status
    int m_cameraIndex;              ///< Camera index
    int m_targetWidth;              ///< Target width
    int m_targetHeight;             ///< Target height
};