#include "mainwindow.h"
#include "report_generator.h"
#include <opencv2/opencv.hpp>
#include <QApplication>
#include <QImage>
#include <QPixmap>
#include <QDebug>
#include <QDateTime>
#include <QMessageBox>
#include <QFileDialog>
#include <QStandardPaths>
#include <QKeyEvent>
#include <algorithm>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , centralWidget(nullptr)
    , videoLabel(nullptr)
    , startBtn(nullptr)
    , stopBtn(nullptr)
    , exportBtn(nullptr)
    , progressBar(nullptr)
    , statusLabel(nullptr)
    , metricsLabel(nullptr)
    , frameTimer(nullptr)
    , camera(nullptr)
    , pupilTracker(nullptr)
    , stimuli(nullptr)
    , isTestRunning(false)
    , isWaitingForCamera(false)
    , frameIndex(0)
    , testStartTime(0)
    , testDurationSec(DEFAULT_TEST_DURATION)
{
    setupUI();
    
    qDebug() << "UI setup complete";
    
    // Initialize components WITH camera for real eye tracking
    qDebug() << "Creating components...";
    
    // Try to create camera with error handling
    try {
        camera = new CameraCapture(0, this);  // Enable camera
        qDebug() << "Camera object created successfully";
    } catch (const std::exception& e) {
        qDebug() << "Exception creating camera:" << e.what();
        camera = nullptr;
    }
    
    pupilTracker = new PupilDetection(this);
    qDebug() << "PupilDetection created";
    
    stimuli = new StimuliController(CAMERA_WIDTH, CAMERA_HEIGHT);
    qDebug() << "StimuliController created";
    
    frameTimer = new QTimer(this);
    emergencyTimer = new QTimer(this);
    cameraTimeoutTimer = new QTimer(this);
    countdownTimer = new QTimer(this);
    qDebug() << "Timers created";
    
    // Connect signals
    connect(frameTimer, &QTimer::timeout, this, &MainWindow::updateFrame);
    connect(emergencyTimer, &QTimer::timeout, this, &MainWindow::emergencyStop);
    connect(cameraTimeoutTimer, &QTimer::timeout, this, &MainWindow::onCameraTimeout);
    connect(countdownTimer, &QTimer::timeout, this, &MainWindow::updateCountdown);
    
    // Connect camera signals if camera was created successfully
    if (camera) {
        connect(camera, &CameraCapture::cameraStatusChanged, this, &MainWindow::onCameraStatusChanged);
        connect(camera, &CameraCapture::errorOccurred, this, &MainWindow::onCameraError);
        qDebug() << "Camera signals connected";
    }
    
    connect(pupilTracker, &PupilDetection::pupilDetected, this, &MainWindow::onPupilDetected);
    qDebug() << "Signals connected";
    
    // Configure emergency timer (60 seconds max test time)
    emergencyTimer->setSingleShot(true);
    
    // Configure camera timeout timer (10 seconds for camera activation)
    cameraTimeoutTimer->setSingleShot(true);
    
    // Configure countdown timer (1 second intervals)
    countdownTimer->setSingleShot(false);
    
    // Set window properties for fullscreen
    setWindowTitle("EyeFallRisk - Pupil Tracking MVP");
    showFullScreen();  // Make the window fullscreen
    setStyleSheet("background-color: #1e1e1e;");  // Dark theme for better focus
    
    updateStatus();
}

MainWindow::~MainWindow()
{
    if (frameTimer && frameTimer->isActive()) {
        frameTimer->stop();
    }
    
    if (camera) {
        camera->release();
    }
    
    delete stimuli;
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Configurar ventana para usar toda la pantalla
    setWindowState(Qt::WindowFullScreen);
    setStyleSheet("QMainWindow { background-color: #1e1e1e; }");
    
    // Main horizontal layout: Left Panel | Camera | Right Panel
    QHBoxLayout* mainHorizontalLayout = new QHBoxLayout(centralWidget);
    mainHorizontalLayout->setSpacing(5);
    mainHorizontalLayout->setContentsMargins(5, 5, 5, 5);
    
    // Left panel for controls
    QWidget* leftPanel = new QWidget(this);
    leftPanel->setFixedWidth(200);
    leftPanel->setStyleSheet("background-color: #2b2b2b; border-radius: 8px; padding: 10px;");
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    
    // Right panel for additional controls and info
    QWidget* rightPanel = new QWidget(this);
    rightPanel->setFixedWidth(200);
    rightPanel->setStyleSheet("background-color: #2b2b2b; border-radius: 8px; padding: 10px;");
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    
    // Center area for camera
    QWidget* centerPanel = new QWidget(this);
    QVBoxLayout* centerLayout = new QVBoxLayout(centerPanel);
    centerLayout->setContentsMargins(0, 0, 0, 0);  // Sin márgenes
    centerLayout->setSpacing(0);  // Sin espaciado
    
    // Video display - maintain aspect ratio, centered, use all available height
    videoLabel = new QLabel(this);
    videoLabel->setStyleSheet("border: 2px solid #4CAF50; background-color: black;");
    videoLabel->setAlignment(Qt::AlignCenter);
    videoLabel->setText("Camera Feed - Centered");
    videoLabel->setScaledContents(false);  // Don't scale contents to avoid distortion
    videoLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    videoLabel->setMinimumSize(640, 480);  // Minimum size but can grow
    
    // Create a container for the video to center it properly
    QWidget* videoContainer = new QWidget(this);
    QHBoxLayout* videoContainerLayout = new QHBoxLayout(videoContainer);
    videoContainerLayout->setContentsMargins(0, 0, 0, 0);  // Sin márgenes
    videoContainerLayout->setSpacing(0);  // Sin espaciado
    videoContainerLayout->addStretch();
    videoContainerLayout->addWidget(videoLabel);
    videoContainerLayout->addStretch();
    
    // Create countdown label overlay
    countdownLabel = new QLabel(videoContainer);
    countdownLabel->setStyleSheet(
        "QLabel {"
        "   color: #4CAF50;"
        "   font-size: 72px;"
        "   font-weight: bold;"
        "   background-color: rgba(0, 0, 0, 180);"
        "   border-radius: 15px;"
        "   padding: 20px;"
        "}"
    );
    countdownLabel->setAlignment(Qt::AlignCenter);
    countdownLabel->setText("15");
    countdownLabel->setVisible(false);  // Hidden by default
    
    // Position countdown label in center of video container
    countdownLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    countdownLabel->raise();  // Bring to front
    
    // La cámara ocupa toda la altura disponible
    centerLayout->addWidget(videoContainer, 1);
    
    // LEFT PANEL CONTROLS
    QLabel* leftTitle = new QLabel("Controls", leftPanel);
    leftTitle->setStyleSheet("color: #4CAF50; font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    leftTitle->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(leftTitle);
    
    startBtn = new QPushButton("Start Test", leftPanel);
    startBtn->setMinimumSize(160, 50);
    startBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");
    connect(startBtn, &QPushButton::clicked, this, &MainWindow::startTest);
    leftLayout->addWidget(startBtn);
    
    stopBtn = new QPushButton("Stop Test", leftPanel);
    stopBtn->setMinimumSize(160, 50);
    stopBtn->setEnabled(false);
    stopBtn->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #da190b; } QPushButton:disabled { background-color: #666; }");
    connect(stopBtn, &QPushButton::clicked, this, &MainWindow::stopTest);
    leftLayout->addWidget(stopBtn);
    
    leftLayout->addSpacing(20);
    
    // Progress bar in left panel
    progressBar = new QProgressBar(leftPanel);
    progressBar->setVisible(false);
    progressBar->setMinimumHeight(20);
    progressBar->setStyleSheet("QProgressBar { border: 2px solid #444; border-radius: 5px; text-align: center; background-color: #1e1e1e; color: white; } QProgressBar::chunk { background-color: #4CAF50; border-radius: 3px; }");
    leftLayout->addWidget(progressBar);
    
    leftLayout->addStretch();
    
    // RIGHT PANEL CONTROLS
    QLabel* rightTitle = new QLabel("Actions", rightPanel);
    rightTitle->setStyleSheet("color: #4CAF50; font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    rightTitle->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(rightTitle);
    
    exportBtn = new QPushButton("Export CSV", rightPanel);
    exportBtn->setMinimumSize(160, 50);
    exportBtn->setEnabled(false);
    exportBtn->setStyleSheet("QPushButton { background-color: #008CBA; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #007B9A; } QPushButton:disabled { background-color: #666; }");
    connect(exportBtn, &QPushButton::clicked, this, &MainWindow::exportResults);
    rightLayout->addWidget(exportBtn);
    
    // Close button
    QPushButton* closeBtn = new QPushButton("Close App", rightPanel);
    closeBtn->setMinimumSize(160, 50);
    closeBtn->setStyleSheet("QPushButton { background-color: #FF6B35; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #E55A2B; }");
    connect(closeBtn, &QPushButton::clicked, this, &QWidget::close);
    rightLayout->addWidget(closeBtn);
    
    rightLayout->addSpacing(20);
    
    // Status information in right panel
    statusLabel = new QLabel("Ready to start test", rightPanel);
    statusLabel->setStyleSheet("font-weight: bold; color: #4CAF50; font-size: 12px; padding: 10px; background-color: #1e1e1e; border-radius: 5px;");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setWordWrap(true);
    rightLayout->addWidget(statusLabel);
    
    rightLayout->addStretch();
    
    // Metrics display in bottom of right panel
    metricsLabel = new QLabel("Metrics will appear here after test", rightPanel);
    metricsLabel->setStyleSheet("font-family: monospace; background-color: #1e1e1e; color: #e0e0e0; padding: 10px; border-radius: 5px; font-size: 10px;");
    metricsLabel->setWordWrap(true);
    metricsLabel->setMaximumHeight(120);
    rightLayout->addWidget(metricsLabel);
    
    // Assemble the main layout
    mainHorizontalLayout->addWidget(leftPanel);
    mainHorizontalLayout->addWidget(centerPanel, 1);  // Center panel gets most space
    mainHorizontalLayout->addWidget(rightPanel);
    
    // Status bar
    statusBar()->showMessage("EyeFallRisk MVP - Fullscreen Ready");
}

void MainWindow::startTest()
{
    resetData();
    
    qDebug() << "Starting test...";
    
    // Check if we have a camera
    if (camera) {
        qDebug() << "Camera available, checking if already active...";
        
        if (camera->isActive()) {
            qDebug() << "Camera already active, starting test immediately";
            actuallyStartTest();
        } else {
            qDebug() << "Camera not active, attempting to open and waiting for activation...";
            
            // Set waiting state
            isWaitingForCamera = true;
            
            // Start 15-second countdown
            countdownSeconds = 15;
            countdownLabel->setText(QString::number(countdownSeconds));
            countdownLabel->setVisible(true);
            centerCountdownLabel();  // Position it in the center
            countdownTimer->start(1000);  // Update every second
            
            // Update UI to show waiting state
            statusLabel->setText("⏳ Esperando activación de cámara...");
            statusBar()->showMessage("Iniciando cámara, esperando frames válidos...");
            startBtn->setEnabled(false);
            
            // Try to open camera
            if (camera->openCamera()) {
                qDebug() << "Camera open initiated, waiting for activation signal...";
                
                // Start timeout timer (15 seconds)
                cameraTimeoutTimer->start(15000);
                
                // The actual test will start when onCameraStatusChanged(true) is called
            } else {
                qDebug() << "Camera failed to open, asking user for simulation mode";
                isWaitingForCamera = false;
                startBtn->setEnabled(true);
                
                QMessageBox msgBox;
                msgBox.setWindowTitle("Camera Error");
                msgBox.setText("Failed to open camera. Would you like to run in simulation mode?");
                msgBox.setInformativeText("Simulation mode will generate realistic pupil data without requiring a camera.");
                msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
                msgBox.setDefaultButton(QMessageBox::Yes);
                
                int result = msgBox.exec();
                if (result != QMessageBox::Yes) {
                    qDebug() << "User cancelled test";
                    updateStatus();
                    return;
                }
                
                qDebug() << "Running in simulation mode without camera";
                actuallyStartTest();
            }
        }
    } else {
        qDebug() << "No camera available, starting in simulation mode";
        actuallyStartTest();
    }
}

void MainWindow::actuallyStartTest()
{
    qDebug() << "Actually starting test now...";
    
    // Reset waiting state
    isWaitingForCamera = false;
    
    // Start test
    testStartTime = QDateTime::currentMSecsSinceEpoch();
    qDebug() << "Starting stimulus controller...";
    stimuli->startTest();
    
    qDebug() << "Starting frame timer with interval:" << FRAME_RATE_MS << "ms";
    frameTimer->start(FRAME_RATE_MS);
    
    // Start emergency timer (60 seconds maximum)
    qDebug() << "Starting emergency timer (60 seconds)";
    emergencyTimer->start(60000); // 60 seconds
    
    isTestRunning = true;
    qDebug() << "Test state set to running";
    
    // Update UI
    startBtn->setEnabled(false);
    stopBtn->setEnabled(true);
    exportBtn->setEnabled(false);
    
    progressBar->setMaximum(testDurationSec);
    progressBar->setValue(0);
    progressBar->setVisible(true);
    
    statusLabel->setText("Test running... Follow the red dot with your eyes");
    statusBar()->showMessage("Test in progress");
    
    qDebug() << "Test started successfully";
}

void MainWindow::stopTest()
{
    qDebug() << "stopTest() called";
    
    if (!isTestRunning && !isWaitingForCamera) {
        qDebug() << "Test was not running and not waiting for camera, returning";
        return;
    }
    
    // Stop all timers
    if (frameTimer->isActive()) {
        frameTimer->stop();
        qDebug() << "Frame timer stopped";
    }
    
    if (emergencyTimer->isActive()) {
        emergencyTimer->stop();
        qDebug() << "Emergency timer stopped";
    }
    
    if (cameraTimeoutTimer->isActive()) {
        cameraTimeoutTimer->stop();
        qDebug() << "Camera timeout timer stopped";
    }
    
    // Reset waiting state
    isWaitingForCamera = false;
    
    camera->release();
    qDebug() << "Camera released";
    
    isTestRunning = false;
    
    // Update UI
    startBtn->setEnabled(true);
    stopBtn->setEnabled(false);
    exportBtn->setEnabled(!pupilDataVec.empty());
    
    progressBar->setVisible(false);
    
    // Analyze results
    if (!pupilDataVec.empty() && !stimulusDataVec.empty()) {
        OculomotorMetrics metrics = analyzer.analyze(pupilDataVec, stimulusDataVec);
        RiskCategory risk = RiskScore::calculate(metrics);
        
        QString riskText;
        switch (risk) {
            case RiskCategory::LOW_RISK: riskText = "LOW"; break;
            case RiskCategory::MODERATE_RISK: riskText = "MODERATE"; break;
            case RiskCategory::HIGH_RISK: riskText = "HIGH"; break;
        }
        
        QString metricsText = QString(
            "Test Results:\\n"
            "Samples: %1\\n"
            "Average Diameter: %2 px\\n"
            "Average Latency: %3 ms\\n"
            "Average Drift: %4 px\\n"
            "Average Confidence: %5\\n"
            "Risk Level: %6"
        ).arg(metrics.totalSamples)
         .arg(QString::number(metrics.averageDiameter, 'f', 1))
         .arg(QString::number(metrics.latencyMs, 'f', 1))
         .arg(QString::number(metrics.driftPx, 'f', 1))
         .arg(QString::number(metrics.confidenceAvg, 'f', 2))
         .arg(riskText);
        
        metricsLabel->setText(metricsText);
        statusLabel->setText("Test completed successfully");
        statusBar()->showMessage("Test completed - Ready to export");
    } else {
        statusLabel->setText("Test completed - No data collected");
        statusBar()->showMessage("Test completed - No data");
    }
    
    // Clear video display
    videoLabel->clear();
    videoLabel->setText("Camera Feed");
    
    qDebug() << "Test stopped. Collected" << pupilDataVec.size() << "pupil samples and" 
             << stimulusDataVec.size() << "stimulus events";
}

void MainWindow::updateFrame()
{
    if (!isTestRunning) {
        qDebug() << "updateFrame called but test not running, returning";
        return;
    }
    
    static int frameCount = 0;
    frameCount++;
    
    // Add periodic debugging every 30 frames (~1 second)
    if (frameCount % 30 == 0) {
        qDebug() << "updateFrame called, frame count:" << frameCount;
    }
    
    // Check test duration
    qint64 elapsedMs = QDateTime::currentMSecsSinceEpoch() - testStartTime;
    int elapsedSec = static_cast<int>(elapsedMs / 1000);
    
    if (elapsedSec >= testDurationSec) {
        qDebug() << "Test duration reached, stopping test";
        stopTest();
        return;
    }
    
    // Update progress
    progressBar->setValue(elapsedSec);
    
    cv::Mat frame;
    bool usingSimulatedFrame = false;
    
    try {
        // Get frame from camera (or create simulated frame if no camera)
        if (camera != nullptr) {
            frame = camera->getFrame();
            
            if (frame.empty()) {
                // Create a simulated black frame for demo purposes
                frame = cv::Mat::zeros(CAMERA_HEIGHT, CAMERA_WIDTH, CV_8UC3);
                usingSimulatedFrame = true;
                if (frameCount % 60 == 0) { // Log every 2 seconds
                    qDebug() << "Using simulated frame (camera returned empty)";
                }
            }
        } else {
            // No camera available - create simulated frame
            frame = cv::Mat::zeros(CAMERA_HEIGHT, CAMERA_WIDTH, CV_8UC3);
            usingSimulatedFrame = true;
            if (frameCount % 60 == 0) { // Log every 2 seconds
                qDebug() << "Using simulated frame (no camera object)";
            }
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception getting frame:" << e.what();
        frame = cv::Mat::zeros(CAMERA_HEIGHT, CAMERA_WIDTH, CV_8UC3);
        usingSimulatedFrame = true;
    }
    
    // Detect pupil with error handling
    PupilData pData;
    try {
        if (pupilTracker != nullptr) {
            pData = pupilTracker->detect(frame);
            if (pData.isValid) {
                pupilDataVec.push_back(pData);
            }
        } else {
            qDebug() << "PupilTracker is null, creating default data";
            // Create default invalid pupil data
            pData = PupilData();
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception in pupil detection:" << e.what();
        // Create default invalid pupil data
        pData = PupilData();
    }
    
    // Update stimulus with error handling
    StimulusEvent sData;
    try {
        if (stimuli != nullptr) {
            stimuli->updateStimulus();
            sData = stimuli->getCurrentStimulus();
            stimulusDataVec.push_back(sData);
        } else {
            qDebug() << "Stimuli controller is null, creating default stimulus";
            // Create default stimulus event
            sData.position = QPoint(CAMERA_WIDTH/2, CAMERA_HEIGHT/2);
            sData.timestamp = QDateTime::currentMSecsSinceEpoch() / 1000.0;
            stimulusDataVec.push_back(sData);
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception in stimulus update:" << e.what();
        // Create default stimulus event
        sData.position = QPoint(CAMERA_WIDTH/2, CAMERA_HEIGHT/2);
        sData.timestamp = QDateTime::currentMSecsSinceEpoch() / 1000.0;
        stimulusDataVec.push_back(sData);
    }
    
    // Draw graphics with error handling
    try {
        // Draw stimulus on frame
        cv::circle(frame, cv::Point(sData.position.x(), sData.position.y()),
                   15, cv::Scalar(0, 0, 255), -1); // Red circle
        
        // Draw pupil detection if valid
        if (pData.isValid) {
            cv::circle(frame, cv::Point(static_cast<int>(pData.center.x()), 
                                       static_cast<int>(pData.center.y())),
                       static_cast<int>(pData.diameter / 2), cv::Scalar(0, 255, 0), 2); // Green circle
        }
        
        // Convert and display frame with proper aspect ratio
        QImage qimg = matToQImage(frame);
        if (!qimg.isNull()) {
            // Get the available size for the video label (parent container size)
            QSize containerSize = videoLabel->parentWidget()->size();
            
            // Calculate scaling to fit the container height while maintaining aspect ratio
            QSize imageSize = qimg.size();
            double scaleY = (double)containerSize.height() / imageSize.height();
            double scaleX = (double)containerSize.width() / imageSize.width();
            
            // Use the height-based scale to maximize camera size
            double scale = scaleY;
            
            // But don't exceed container width
            if (imageSize.width() * scale > containerSize.width()) {
                scale = scaleX;
            }
            
            // Calculate new size maintaining aspect ratio but maximizing height
            int newWidth = (int)(imageSize.width() * scale);
            int newHeight = (int)(imageSize.height() * scale);
            
            // Scale the image smoothly
            QImage scaledImage = qimg.scaled(newWidth, newHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            
            // Set the scaled image
            videoLabel->setPixmap(QPixmap::fromImage(scaledImage));
            
            // Allow the label to expand to use available space
            videoLabel->setMinimumSize(newWidth, newHeight);
        } else {
            if (frameCount % 60 == 0) {
                qDebug() << "Warning: matToQImage returned null image";
            }
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception in drawing/conversion:" << e.what();
        // Continue without updating display
    }
    
    frameIndex++;
    
    // Update status
    QString status = QString("Test running - Time: %1/%2s - Samples: %3")
                    .arg(elapsedSec)
                    .arg(testDurationSec)
                    .arg(pupilDataVec.size());
    statusBar()->showMessage(status);
}

void MainWindow::updateCountdown()
{
    countdownSeconds--;
    
    if (countdownSeconds <= 0) {
        // Countdown finished, hide the label and stop timer
        countdownTimer->stop();
        countdownLabel->setVisible(false);
    } else {
        // Update countdown display
        countdownLabel->setText(QString::number(countdownSeconds));
        centerCountdownLabel();
    }
}

void MainWindow::centerCountdownLabel()
{
    if (!countdownLabel || !videoLabel) return;
    
    // Get the video container size and position
    QWidget* videoContainer = videoLabel->parentWidget();
    if (!videoContainer) return;
    
    QRect containerRect = videoContainer->rect();
    QSize labelSize = countdownLabel->sizeHint();
    
    // Calculate center position
    int x = (containerRect.width() - labelSize.width()) / 2;
    int y = (containerRect.height() - labelSize.height()) / 2;
    
    // Position the countdown label in the center
    countdownLabel->setGeometry(x, y, labelSize.width(), labelSize.height());
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    
    // Reposition countdown label if it's visible
    if (countdownLabel && countdownLabel->isVisible()) {
        centerCountdownLabel();
    }
}

void MainWindow::exportResults()
{
    if (pupilDataVec.empty()) {
        QMessageBox::information(this, "Export", "No data to export");
        return;
    }
    
    // Get file path
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString defaultFileName = QString("EyeFallRisk_%1.csv")
                             .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
    
    QString fileName = QFileDialog::getSaveFileName(this, 
                                                   "Export Test Results",
                                                   defaultPath + "/" + defaultFileName,
                                                   "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) {
        return;
    }
    
    // Analyze data
    OculomotorMetrics metrics = analyzer.analyze(pupilDataVec, stimulusDataVec);
    
    // Export to CSV
    if (ReportGenerator::exportCSV(pupilDataVec, stimulusDataVec, metrics, fileName)) {
        QMessageBox::information(this, "Export Successful", 
                               QString("Data exported successfully to:\\n%1").arg(fileName));
    } else {
        QMessageBox::critical(this, "Export Failed", 
                            "Failed to export data to CSV file");
    }
}

void MainWindow::onCameraStatusChanged(bool isActive)
{
    qDebug() << "Camera status changed to:" << (isActive ? "ACTIVE" : "INACTIVE");
    
    if (isActive && isWaitingForCamera) {
        qDebug() << "Camera is now active and we were waiting for it, starting test...";
        
        // Stop timeout timer and countdown
        cameraTimeoutTimer->stop();
        countdownTimer->stop();
        countdownLabel->setVisible(false);
        
        // Set camera resolution now that it's active
        camera->setResolution(CAMERA_WIDTH, CAMERA_HEIGHT);
        
        // Start the actual test
        actuallyStartTest();
    }
    
    updateStatus();
}

void MainWindow::onCameraTimeout()
{
    qDebug() << "Camera activation timeout occurred";
    
    if (isWaitingForCamera) {
        isWaitingForCamera = false;
        startBtn->setEnabled(true);
        
        // Stop countdown timer and hide label
        countdownTimer->stop();
        countdownLabel->setVisible(false);
        
        QMessageBox::warning(this, "Camera Timeout",
                           "Camera took more than 15 seconds to activate. Would you like to run in simulation mode instead?");
        
        // Ask user if they want to continue in simulation mode
        QMessageBox msgBox;
        msgBox.setWindowTitle("Camera Timeout");
        msgBox.setText("Camera activation timed out after 10 seconds.");
        msgBox.setInformativeText("Would you like to continue in simulation mode?");
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::Yes);
        
        int result = msgBox.exec();
        if (result == QMessageBox::Yes) {
            qDebug() << "User chose simulation mode after timeout";
            actuallyStartTest();
        } else {
            qDebug() << "User cancelled after camera timeout";
            updateStatus();
        }
    }
}

void MainWindow::onCameraError(const QString& error)
{
    qDebug() << "Camera error:" << error;
    
    // Show error to user
    statusBar()->showMessage(QString("Camera Error: %1").arg(error), 5000);
    
    // If test is running, offer to continue in simulation mode
    if (isTestRunning) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, 
            "Camera Error During Test",
            QString("Camera error occurred: %1\n\nWould you like to continue the test in simulation mode?").arg(error),
            QMessageBox::Yes | QMessageBox::No);
            
        if (reply == QMessageBox::No) {
            stopTest();
        }
        // If Yes, continue running - updateFrame will handle null camera gracefully
    }
}

void MainWindow::onPupilDetected(const PupilData& data)
{
    Q_UNUSED(data)
    // Could update real-time metrics here if needed
}

void MainWindow::emergencyStop()
{
    qDebug() << "EMERGENCY STOP: Test has been running too long, force stopping";
    
    QMessageBox::warning(this, "Emergency Stop", 
                        "Test has been running longer than expected and will be stopped for safety.");
    
    stopTest();
}

void MainWindow::resetData()
{
    pupilDataVec.clear();
    stimulusDataVec.clear();
    frameIndex = 0;
    metricsLabel->setText("Metrics will appear here after test");
}

void MainWindow::updateStatus()
{
    // Update status based on current state
    if (isTestRunning) {
        return; // Don't update during test
    }
    
    if (isWaitingForCamera) {
        statusLabel->setText("⏳ Activating camera, please wait...");
        statusBar()->showMessage("Camera activation in progress...");
        return;
    }
    
    if (camera && camera->isActive()) {
        statusLabel->setText("📷 Camera active - Ready for real eye tracking");
        statusBar()->showMessage("Camera connected and ready");
    } else if (camera) {
        statusLabel->setText("⚠️ Camera not active - Will use simulation mode");
        statusBar()->showMessage("Camera not connected - simulation mode will be used");
    } else {
        statusLabel->setText("🎮 Simulation mode - Ready to start test");
        statusBar()->showMessage("Running in simulation mode");
    }
}

QImage MainWindow::matToQImage(const cv::Mat& mat)
{
    if (mat.empty()) {
        qDebug() << "matToQImage: empty matrix";
        return QImage();
    }
    
    try {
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
                qDebug() << "matToQImage: unsupported matrix type:" << mat.type();
                break;
        }
    } catch (const std::exception& e) {
        qDebug() << "Exception in matToQImage:" << e.what();
    }
    
    return QImage();
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        if (isFullScreen()) {
            showNormal();  // Exit fullscreen
            setFixedSize(1200, 800);  // Set a reasonable windowed size
        } else {
            showFullScreen();  // Enter fullscreen
        }
    } else if (event->key() == Qt::Key_F11) {
        // Alternative fullscreen toggle
        if (isFullScreen()) {
            showNormal();
            setFixedSize(1200, 800);
        } else {
            showFullScreen();
        }
    } else {
        // Pass event to parent
        QMainWindow::keyPressEvent(event);
    }
}