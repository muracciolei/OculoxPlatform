#include "camera_capture.h"
#include <QDebug>
#include <QDateTime>
#include <QApplication>

// ============================================================================
// CameraWorker Implementation - Based on working CameraManager
// ============================================================================

CameraWorker::CameraWorker(QObject* parent)
    : QObject(parent)
    , m_captureTimer(new QTimer(this))
    , m_isCapturing(false)
    , m_isReady(false)
    , m_readyFrameCount(0)
    , m_targetWidth(640)
    , m_targetHeight(480)
    , m_targetFPS(30.0)
    , m_frameCount(0)
    , m_lastFrameTime(0)
{
    // Configure timer for continuous capture
    m_captureTimer->setSingleShot(false);
    connect(m_captureTimer, &QTimer::timeout, this, &CameraWorker::captureFrame);
}

CameraWorker::~CameraWorker()
{
    stopCapture();
}

void CameraWorker::startCapture(int cameraIndex)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_isCapturing) {
        stopCapture();
    }
    
    qDebug() << "Starting camera capture from camera" << cameraIndex;
    
    // Try to open camera with OpenCV
    m_capture.open(cameraIndex);
    
    if (!m_capture.isOpened()) {
        QString errorMsg = QString("Could not open camera %1").arg(cameraIndex);
        qWarning() << errorMsg;
        emit errorOccurred(errorMsg);
        return;
    }
    
    // Configure camera parameters
    configureCameraParameters();
    
    // Verify configuration was successful
    if (!m_capture.isOpened()) {
        emit errorOccurred("Error configuring camera");
        return;
    }
    
    m_isCapturing = true;
    m_isReady = false;  // Reset ready state
    m_readyFrameCount = 0;  // Reset frame count
    m_frameCount = 0;
    m_lastFrameTime = QDateTime::currentMSecsSinceEpoch();
    
    // Start periodic capture
    int interval = static_cast<int>(1000.0 / m_targetFPS);
    m_captureTimer->start(interval);
    
    // Don't emit cameraStatusChanged(true) yet - wait for valid frames
    qDebug() << "Camera capture started, waiting for valid frames...";
}

void CameraWorker::stopCapture()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_isCapturing) {
        return;
    }
    
    qDebug() << "Stopping video capture";
    
    m_captureTimer->stop();
    m_isCapturing = false;
    m_isReady = false;  // Reset ready state
    m_readyFrameCount = 0;  // Reset frame count
    
    if (m_capture.isOpened()) {
        m_capture.release();
    }
    
    emit cameraStatusChanged(false);
    qDebug() << "Capture stopped";
}

void CameraWorker::setResolution(int width, int height)
{
    QMutexLocker locker(&m_mutex);
    
    m_targetWidth = width;
    m_targetHeight = height;
    
    if (m_capture.isOpened()) {
        m_capture.set(cv::CAP_PROP_FRAME_WIDTH, width);
        m_capture.set(cv::CAP_PROP_FRAME_HEIGHT, height);
        qDebug() << "Resolution updated to" << width << "x" << height;
    }
}

void CameraWorker::setFPS(double fps)
{
    QMutexLocker locker(&m_mutex);
    
    m_targetFPS = fps;
    
    if (m_capture.isOpened()) {
        m_capture.set(cv::CAP_PROP_FPS, fps);
        
        // Update timer interval
        if (m_isCapturing) {
            int interval = static_cast<int>(1000.0 / fps);
            m_captureTimer->setInterval(interval);
        }
        
        qDebug() << "FPS updated to" << fps;
    }
}

void CameraWorker::captureFrame()
{
    if (!m_isCapturing || !m_capture.isOpened()) {
        return;
    }
    
    cv::Mat frame;
    
    // Capture frame from OpenCV
    bool success = m_capture.read(frame);
    
    if (!success || frame.empty()) {
        emit errorOccurred("Error capturing frame from camera");
        return;
    }
    
    // Convert from OpenCV Mat to QImage
    QImage qImage = matToQImage(frame);
    
    if (qImage.isNull()) {
        emit errorOccurred("Error converting frame to QImage");
        return;
    }
    
    // Check if camera is ready (after capturing several valid frames)
    if (!m_isReady) {
        m_readyFrameCount++;
        if (m_readyFrameCount >= 5) {  // Wait for 5 valid frames
            m_isReady = true;
            emit cameraStatusChanged(true);
            qDebug() << "Camera is now ready after" << m_readyFrameCount << "valid frames";
        }
    }
    
    // Emit frame with timestamp
    qint64 timestamp = QDateTime::currentMSecsSinceEpoch();
    emit frameReady(qImage, timestamp);
    
    m_frameCount++;
    m_lastFrameTime = timestamp;
}

QImage CameraWorker::matToQImage(const cv::Mat& mat)
{
    if (mat.empty()) {
        return QImage();
    }
    
    switch (mat.type()) {
        case CV_8UC4: {
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_ARGB32);
            return image.rgbSwapped();
        }
        case CV_8UC3: {
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_RGB888);
            return image.rgbSwapped();
        }
        case CV_8UC1: {
            QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8);
            return image;
        }
        default:
            qWarning() << "Unsupported cv::Mat format for conversion to QImage";
            break;
    }
    
    return QImage();
}

void CameraWorker::configureCameraParameters()
{
    if (!m_capture.isOpened()) {
        return;
    }
    
    // Set resolution
    m_capture.set(cv::CAP_PROP_FRAME_WIDTH, m_targetWidth);
    m_capture.set(cv::CAP_PROP_FRAME_HEIGHT, m_targetHeight);
    
    // Set FPS
    m_capture.set(cv::CAP_PROP_FPS, m_targetFPS);
    
    // Additional configurations for better performance
    m_capture.set(cv::CAP_PROP_BUFFERSIZE, 1); // Minimum buffer for low latency
    
    // Verify applied configuration
    double actualWidth = m_capture.get(cv::CAP_PROP_FRAME_WIDTH);
    double actualHeight = m_capture.get(cv::CAP_PROP_FRAME_HEIGHT);
    double actualFPS = m_capture.get(cv::CAP_PROP_FPS);
    
    qDebug() << "Camera configuration:";
    qDebug() << "  Resolution:" << actualWidth << "x" << actualHeight;
    qDebug() << "  FPS:" << actualFPS;
}

// ============================================================================
// CameraCapture Implementation - Based on working CameraManager
// ============================================================================

CameraCapture::CameraCapture(int cameraIndex, QObject* parent)
    : QObject(parent)
    , m_workerThread(nullptr)
    , m_worker(nullptr)
    , m_lastFrameTimestamp(0)
    , m_isActive(false)
    , m_cameraIndex(cameraIndex)
    , m_targetWidth(640)
    , m_targetHeight(480)
{
    qDebug() << "CameraCapture initialized for camera index" << cameraIndex;
}

CameraCapture::~CameraCapture()
{
    cleanup();
    qDebug() << "CameraCapture destroyed";
}

bool CameraCapture::openCamera()
{
    if (m_isActive) {
        qDebug() << "Camera already active, stopping first";
        release();
    }
    
    qDebug() << "Starting camera" << m_cameraIndex;
    
    initializeWorkerThread();
    
    if (!m_worker) {
        qDebug() << "Failed to initialize worker thread";
        return false;
    }
    
    // Set resolution before starting
    m_worker->setResolution(m_targetWidth, m_targetHeight);
    
    // Start capture in worker thread
    QMetaObject::invokeMethod(m_worker, "startCapture", 
                              Qt::QueuedConnection, 
                              Q_ARG(int, m_cameraIndex));
    
    return true; // Actual success will be reported via signals
}

void CameraCapture::release()
{
    qDebug() << "Releasing camera";
    cleanup();
    m_isActive = false;
    emit cameraStatusChanged(false);
}

cv::Mat CameraCapture::getFrame()
{
    QMutexLocker locker(&m_frameMutex);
    return m_currentFrame.clone(); // Return copy for thread safety
}

bool CameraCapture::isActive() const
{
    return m_isActive;
}

void CameraCapture::setResolution(int width, int height)
{
    m_targetWidth = width;
    m_targetHeight = height;
    
    if (m_worker) {
        QMetaObject::invokeMethod(m_worker, "setResolution", 
                                  Qt::QueuedConnection,
                                  Q_ARG(int, width), 
                                  Q_ARG(int, height));
    }
}

void CameraCapture::handleFrameReady(const QImage& frame, qint64 timestamp)
{
    QMutexLocker locker(&m_frameMutex);
    
    // Convert QImage back to cv::Mat for compatibility with existing code
    if (!frame.isNull()) {
        QImage rgbImage = frame.convertToFormat(QImage::Format_RGB888);
        cv::Mat mat(rgbImage.height(), rgbImage.width(), CV_8UC3, 
                   (void*)rgbImage.constBits(), rgbImage.bytesPerLine());
        m_currentFrame = mat.clone(); // Clone to ensure data persistence
        m_currentQImage = frame;
        m_lastFrameTimestamp = timestamp;
    }
}

void CameraCapture::handleWorkerError(const QString& errorString)
{
    qDebug() << "Camera worker error:" << errorString;
    emit errorOccurred(errorString);
}

void CameraCapture::handleCameraStatusChange(bool isOpen)
{
    m_isActive = isOpen;
    emit cameraStatusChanged(isOpen);
    
    if (isOpen) {
        qDebug() << "Camera activated successfully";
    } else {
        qDebug() << "Camera deactivated";
    }
}

void CameraCapture::initializeWorkerThread()
{
    if (m_workerThread && m_worker) {
        cleanup(); // Clean up existing thread
    }
    
    // Create worker thread
    m_workerThread = new QThread(this);
    m_worker = new CameraWorker();
    m_worker->moveToThread(m_workerThread);
    
    // Connect signals
    connect(m_worker, &CameraWorker::frameReady, 
            this, &CameraCapture::handleFrameReady);
    connect(m_worker, &CameraWorker::errorOccurred, 
            this, &CameraCapture::handleWorkerError);
    connect(m_worker, &CameraWorker::cameraStatusChanged, 
            this, &CameraCapture::handleCameraStatusChange);
    
    // Clean up worker when thread finishes
    connect(m_workerThread, &QThread::finished, 
            m_worker, &QObject::deleteLater);
    
    // Start thread
    m_workerThread->start();
    
    qDebug() << "Worker thread initialized";
}

void CameraCapture::cleanup()
{
    if (m_worker) {
        // Stop capture in worker thread
        QMetaObject::invokeMethod(m_worker, "stopCapture", Qt::QueuedConnection);
    }
    
    if (m_workerThread) {
        // Wait for thread to finish gracefully
        m_workerThread->quit();
        if (!m_workerThread->wait(3000)) { // Wait up to 3 seconds
            qWarning() << "Worker thread did not finish gracefully, terminating";
            m_workerThread->terminate();
            m_workerThread->wait(1000);
        }
        
        m_workerThread->deleteLater();
        m_workerThread = nullptr;
    }
    
    m_worker = nullptr;
    
    // Clear current frame
    QMutexLocker locker(&m_frameMutex);
    m_currentFrame = cv::Mat();
    m_currentQImage = QImage();
}

#include "camera_capture.moc"