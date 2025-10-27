#pragma once
#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>
#include <QStatusBar>
#include <QResizeEvent>
#include <vector>
#include "camera_capture.h"
#include "pupil_detection.h"
#include "stimuli_controller.h"
#include "oculomotor_analyzer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void startTest();
    void actuallyStartTest();
    void stopTest();
    void updateFrame();
    void exportResults();
    void onCameraStatusChanged(bool isActive);
    void onCameraError(const QString& error);
    void onPupilDetected(const PupilData& data);
    void onCameraTimeout(); // Handle camera activation timeout
    void emergencyStop(); // Emergency stop function
    void updateCountdown(); // Update countdown timer
    void centerCountdownLabel(); // Center countdown label in video area

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void setupUI();
    void resetData();
    void updateStatus();
    void keyPressEvent(QKeyEvent* event) override;  // Handle key presses
    QImage matToQImage(const cv::Mat& mat);
    
    // UI Components
    QWidget* centralWidget;
    QLabel* videoLabel;
    QPushButton* startBtn;
    QPushButton* stopBtn;
    QPushButton* exportBtn;
    QProgressBar* progressBar;
    QLabel* statusLabel;
    QLabel* metricsLabel;
    QLabel* countdownLabel;  // Timer countdown display
    
    // Core Components
    QTimer* frameTimer;
    QTimer* emergencyTimer;  // Emergency timeout timer
    QTimer* cameraTimeoutTimer;  // Camera activation timeout
    QTimer* countdownTimer;  // Countdown timer
    CameraCapture* camera;
    PupilDetection* pupilTracker;
    StimuliController* stimuli;
    OculomotorAnalyzer analyzer;
    
    // Data Storage
    std::vector<PupilData> pupilDataVec;
    std::vector<StimulusEvent> stimulusDataVec;
    
    // Test State
    bool isTestRunning;
    bool isWaitingForCamera;
    int frameIndex;
    qint64 testStartTime;
    int testDurationSec;
    int countdownSeconds;  // Countdown timer seconds
    
    // Constants
    static const int CAMERA_WIDTH = 640;
    static const int CAMERA_HEIGHT = 480;
    static const int FRAME_RATE_MS = 33; // ~30 FPS
    static const int DEFAULT_TEST_DURATION = 30; // 30 seconds
};