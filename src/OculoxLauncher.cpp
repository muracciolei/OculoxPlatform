#include "OculoxLauncher.h"
#include <QDebug>
#include <QDesktopServices>
#include <QUrl>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <cstdlib>  // For system()

OculoxLauncher::OculoxLauncher(QWidget *parent)
    : QMainWindow(parent)
    , m_centralWidget(nullptr)
    , m_pupilTrackerButton(nullptr)
    , m_eyeFallRiskButton(nullptr)
    , m_exitButton(nullptr)
    , m_titleLabel(nullptr)
    , m_subtitleLabel(nullptr)
    , m_footerLabel(nullptr)
    , m_currentProcess(nullptr)
    , m_loadingSplash(nullptr)
{
    setupUI();
    
    setWindowTitle("Oculox Platform Launcher");
    
    // Set minimum size but allow resizing
    setMinimumSize(500, 400);
    
    // Start maximized but allow user to resize
    showMaximized();
    
    // Apply dark theme styling
    setStyleSheet(
        "QMainWindow {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #2c3e50, stop:1 #34495e);"
        "    border-radius: 10px;"
        "}"
    );
}

OculoxLauncher::~OculoxLauncher()
{
    if (m_currentProcess && m_currentProcess->state() != QProcess::NotRunning) {
        m_currentProcess->kill();
        m_currentProcess->waitForFinished(3000);
    }
}

void OculoxLauncher::setupUI()
{
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    auto* mainLayout = new QVBoxLayout(m_centralWidget);
    mainLayout->setSpacing(20); // Reduced spacing for better distribution
    mainLayout->setContentsMargins(50, 30, 50, 30); // Smaller margins for better fit
    
    // Add minimal top stretch
    mainLayout->addStretch(1);
    
    // Header section
    m_titleLabel = new QLabel("🔬 Oculox Platform", this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 36px;" // Reduced font size for better proportion
        "    font-weight: bold;"
        "    color: #ecf0f1;"
        "    padding: 20px;" // Reduced padding
        "    background: rgba(52, 152, 219, 0.1);"
        "    border-radius: 12px;" // Smaller border radius
        "    border: 2px solid #3498db;" // Thinner border
        "}"
    );
    mainLayout->addWidget(m_titleLabel);
    
    m_subtitleLabel = new QLabel("Advanced Eye Tracking & Analysis Suite", this);
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    m_subtitleLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 16px;" // Reduced subtitle font
        "    color: #bdc3c7;"
        "    padding: 8px;"
        "}"
    );
    mainLayout->addWidget(m_subtitleLabel);
    
    mainLayout->addSpacing(20); // Reduced space before buttons
    
    // Buttons section - centered with appropriate width
    auto* buttonsWidget = new QWidget();
    buttonsWidget->setMaximumWidth(600); // Smaller button width for better proportion
    auto* buttonsLayout = new QVBoxLayout(buttonsWidget);
    buttonsLayout->setSpacing(15); // Reduced space between buttons
    
    // Pupil Tracker Demo Button
    m_pupilTrackerButton = new QPushButton("📹 Pupil Tracker Demo", this);
    m_pupilTrackerButton->setMinimumHeight(70); // Smaller button height
    m_pupilTrackerButton->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #27ae60, stop:1 #229954);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 12px;" // Smaller border radius
        "    font-size: 18px;" // Smaller font
        "    font-weight: bold;"
        "    padding: 15px;" // Reduced padding
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #2ecc71, stop:1 #27ae60);"
        "    transform: translateY(-3px);" // Slightly more hover effect
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #229954, stop:1 #1e8449);"
        "}"
    );
    connect(m_pupilTrackerButton, &QPushButton::clicked, this, &OculoxLauncher::launchPupilTracker);
    buttonsLayout->addWidget(m_pupilTrackerButton);
    
    // Eye Fall Risk Button
    m_eyeFallRiskButton = new QPushButton("⚖️ EyeFallRisk Analysis", this);
    m_eyeFallRiskButton->setMinimumHeight(70); // Smaller button height
    m_eyeFallRiskButton->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #3498db, stop:1 #2980b9);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 12px;" // Smaller border radius
        "    font-size: 18px;" // Smaller font
        "    font-weight: bold;"
        "    padding: 15px;" // Reduced padding
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #5dade2, stop:1 #3498db);"
        "    transform: translateY(-2px);" // Reduced hover effect
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #2980b9, stop:1 #21618c);"
        "}"
    );
    connect(m_eyeFallRiskButton, &QPushButton::clicked, this, &OculoxLauncher::launchEyeFallRisk);
    buttonsLayout->addWidget(m_eyeFallRiskButton);
    
    // Center the buttons widget
    auto* buttonsCenterLayout = new QHBoxLayout();
    buttonsCenterLayout->addStretch();
    buttonsCenterLayout->addWidget(buttonsWidget);
    buttonsCenterLayout->addStretch();
    
    mainLayout->addLayout(buttonsCenterLayout);
    
    mainLayout->addStretch(1); // Reduced stretch for better balance
    
    // Exit button - centered and larger for maximized window
    auto* exitButtonLayout = new QHBoxLayout();
    exitButtonLayout->addStretch();
    
    m_exitButton = new QPushButton("❌ Exit", this);
    m_exitButton->setMinimumHeight(50); // Smaller exit button
    m_exitButton->setMinimumWidth(150); // Narrower exit button
    m_exitButton->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #e74c3c, stop:1 #c0392b);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 10px;" // Smaller border radius
        "    font-size: 16px;" // Smaller font
        "    font-weight: bold;"
        "    padding: 12px;" // Less padding
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #ec7063, stop:1 #e74c3c);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #c0392b, stop:1 #a93226);"
        "}"
    );
    connect(m_exitButton, &QPushButton::clicked, this, &OculoxLauncher::exitApplication);
    
    exitButtonLayout->addWidget(m_exitButton);
    exitButtonLayout->addStretch();
    mainLayout->addLayout(exitButtonLayout);
    
    mainLayout->addSpacing(15); // Reduced space before footer
    
    // Footer - optimized for maximized window
    m_footerLabel = new QLabel("Developed by Ivan Muracciole for Oculox, Oct. 2025", this);
    m_footerLabel->setAlignment(Qt::AlignCenter);
    m_footerLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 12px;" // Smaller font for better proportion
        "    color: #7f8c8d;"
        "    padding: 15px;" // Reduced padding
        "    background: rgba(44, 62, 80, 0.3);"
        "    border-radius: 8px;"
        "    margin: 10px;"
        "    font-style: italic;"
        "}"
    );
    mainLayout->addWidget(m_footerLabel);
}

void OculoxLauncher::centerWindow()
{
    // Center the window on the screen
    const QRect screenGeometry = QApplication::primaryScreen()->geometry();
    const QRect windowGeometry = geometry();
    move((screenGeometry.width() - windowGeometry.width()) / 2,
         (screenGeometry.height() - windowGeometry.height()) / 2);
}

QString OculoxLauncher::findExecutablePath(const QString& relativePath, const QString& executableName)
{
    QDir currentDir = QDir::current();
    qDebug() << "Searching for executable:" << executableName;
    qDebug() << "Current working directory:" << currentDir.absolutePath();
    
    // Try multiple possible locations, including original project locations
    QStringList possiblePaths = {
        // From project root
        currentDir.absoluteFilePath(relativePath + "/build/Release/" + executableName),
        currentDir.absoluteFilePath(relativePath + "/build/Debug/" + executableName),
        // PupilTracker Demo specific locations
        currentDir.absoluteFilePath(relativePath + "/demo_qt6/build/Release/" + executableName),
        currentDir.absoluteFilePath(relativePath + "/demo_qt6/build/Debug/" + executableName),
        currentDir.absoluteFilePath(relativePath + "/demo_qt6_real/build/Release/" + executableName),
        currentDir.absoluteFilePath(relativePath + "/demo_qt6_real/build/Debug/" + executableName),
        // From build/Release directory (go up 2 levels)
        currentDir.absoluteFilePath("../../" + relativePath + "/build/Release/" + executableName),
        currentDir.absoluteFilePath("../../" + relativePath + "/build/Debug/" + executableName),
        // From build directory (go up 1 level)
        currentDir.absoluteFilePath("../" + relativePath + "/build/Release/" + executableName),
        currentDir.absoluteFilePath("../" + relativePath + "/build/Debug/" + executableName),
        // Original project locations (outside Platform folder)
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/EyeFallRisk/build/Release/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/EyeFallRisk/build/Debug/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/EyeFallRisk/build_simple/Release/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/EyeFallRisk/build_simple/Debug/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/demo_qt6/build/Release/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/demo_qt6/build/Debug/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/demo_qt6_real/build/Release/" + executableName,
        "C:/Users/Ivan/Documents/AI/WORKPLACE/Oculox/demo_qt6_real/build/Debug/" + executableName
    };
    
    qDebug() << "Checking paths:";
    for (const QString& path : possiblePaths) {
        qDebug() << "  " << path << "-> exists:" << QFileInfo::exists(path);
        if (QFileInfo::exists(path)) {
            qDebug() << "✓ Found executable at:" << path;
            return path;
        }
    }
    
    qWarning() << "❌ Could not find executable:" << executableName;
    return QString();
}

void OculoxLauncher::showLoadingSplash(const QString& appName)
{
    // Crear splash screen de carga
    m_loadingSplash = new QDialog(this);
    m_loadingSplash->setModal(true);
    m_loadingSplash->setWindowTitle("Loading...");
    m_loadingSplash->setFixedSize(450, 250); // Aumentar tamaño
    m_loadingSplash->setWindowFlags(Qt::Dialog | Qt::WindowTitleHint);
    
    // Layout del splash
    auto* layout = new QVBoxLayout(m_loadingSplash);
    layout->setSpacing(15);
    layout->setContentsMargins(40, 40, 40, 40); // Más margen
    
    // Icono de carga más simple
    auto* iconLabel = new QLabel("⚡", m_loadingSplash); // Cambiar icono
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 42px;"
        "    color: #3498db;"
        "    padding: 5px;"
        "    min-height: 50px;"
        "    max-height: 50px;"
        "}"
    );
    layout->addWidget(iconLabel);
    
    // Texto de carga con mejor ajuste
    auto* loadingLabel = new QLabel(QString("Launching %1").arg(appName), m_loadingSplash);
    loadingLabel->setAlignment(Qt::AlignCenter);
    loadingLabel->setWordWrap(true); // Permitir salto de línea
    loadingLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 14px;" // Reducir ligeramente el tamaño
        "    font-weight: bold;"
        "    color: #2c3e50;"
        "    padding: 10px;"
        "    min-height: 40px;"
        "}"
    );
    layout->addWidget(loadingLabel);
    
    // Barra de progreso
    auto* progressBar = new QProgressBar(m_loadingSplash);
    progressBar->setRange(0, 0); // Animación infinita
    progressBar->setFixedHeight(25); // Altura fija
    progressBar->setStyleSheet(
        "QProgressBar {"
        "    border: 2px solid #bdc3c7;"
        "    border-radius: 8px;"
        "    text-align: center;"
        "    background-color: #ecf0f1;"
        "    height: 25px;"
        "}"
        "QProgressBar::chunk {"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "    stop:0 #3498db, stop:1 #2980b9);"
        "    border-radius: 6px;"
        "}"
    );
    layout->addWidget(progressBar);
    
    // Texto adicional más pequeño
    auto* infoLabel = new QLabel("Please wait while the application starts...", m_loadingSplash);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 11px;"
        "    color: #7f8c8d;"
        "    font-style: italic;"
        "    padding: 5px;"
        "    min-height: 30px;"
        "}"
    );
    layout->addWidget(infoLabel);
    
    // Estilo del splash
    m_loadingSplash->setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "    stop:0 #ecf0f1, stop:1 #bdc3c7);"
        "    border-radius: 12px;"
        "    border: 2px solid #95a5a6;"
        "}"
    );
    
    // Centrar el splash
    m_loadingSplash->move(
        this->geometry().center() - m_loadingSplash->rect().center()
    );
    
    // Mostrar el splash
    m_loadingSplash->show();
    QApplication::processEvents(); // Forzar actualización de UI
}

void OculoxLauncher::launchPupilTracker()
{
    qDebug() << "=== LAUNCHING PUPIL TRACKER DEMO ===";
    
    // Mostrar splash screen de carga
    showLoadingSplash("Pupil Tracker Demo");
    
    // Ruta absoluta completa al ejecutable
    QString fullPath = "C:\\Users\\Ivan\\Documents\\AI\\WORKPLACE\\Oculox_Platform\\pupil_tracker_demo\\demo_qt6_real\\build\\Release\\PupilTrackerDemo.exe";
    QString workingDir = "C:\\Users\\Ivan\\Documents\\AI\\WORKPLACE\\Oculox_Platform\\pupil_tracker_demo\\demo_qt6_real\\build\\Release";
    
    qDebug() << "Full path:" << fullPath;
    qDebug() << "Working directory:" << workingDir;
    
    // Verificar que el archivo existe
    if (!QFileInfo::exists(fullPath)) {
        qWarning() << "❌ File does not exist:" << fullPath;
        
        // Cerrar splash antes de mostrar error
        if (m_loadingSplash) {
            m_loadingSplash->close();
            m_loadingSplash->deleteLater();
            m_loadingSplash = nullptr;
        }
        
        QMessageBox::critical(this, "Launch Error", 
            QString("Could not find PupilTrackerDemo.exe\n\nExpected location:\n%1\n\nPlease ensure the Pupil Tracker Demo is compiled and available.").arg(fullPath));
        return;
    }
    
    qDebug() << "✓ File exists, launching...";
    
    // Método directo con QProcess::startDetached
    bool success = QProcess::startDetached(fullPath, QStringList(), workingDir);
    
    if (success) {
        qDebug() << "✓ Successfully launched PupilTracker Demo!";
        
        // Cerrar splash después de 3 segundos
        QTimer::singleShot(3000, [=]() {
            if (m_loadingSplash) {
                m_loadingSplash->close();
                m_loadingSplash->deleteLater();
                m_loadingSplash = nullptr;
            }
        });
        
        // Esperar un momento y luego intentar maximizar la ventana usando PowerShell
        QTimer::singleShot(5000, [=]() {
            QString maximizeCmd = "powershell -Command \"Add-Type -AssemblyName Microsoft.VisualBasic; [Microsoft.VisualBasic.Interaction]::AppActivate('PupilTrackerDemo'); Add-Type -AssemblyName System.Windows.Forms; [System.Windows.Forms.SendKeys]::SendWait('{F11}')\"";
            QProcess::execute(maximizeCmd);
        });
        
        return;
    }
    
    qWarning() << "❌ QProcess::startDetached failed, trying alternative method...";
    
    // Método 2: Usar QProcess normal
    QProcess *process = new QProcess(this);
    process->setWorkingDirectory(workingDir);
    process->setProgram(fullPath);
    
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
        [=](int exitCode, QProcess::ExitStatus exitStatus) {
            qDebug() << "PupilTracker process finished with code:" << exitCode;
            process->deleteLater();
        });
    
    connect(process, &QProcess::errorOccurred,
        [=](QProcess::ProcessError error) {
            qWarning() << "PupilTracker process error:" << error;
            
            // Cerrar splash en caso de error
            if (m_loadingSplash) {
                m_loadingSplash->close();
                m_loadingSplash->deleteLater();
                m_loadingSplash = nullptr;
            }
            
            QMessageBox::warning(this, "Launch Error", 
                QString("Failed to start PupilTracker Demo:\n%1").arg(process->errorString()));
            process->deleteLater();
        });
    
    process->start();
    
    if (process->waitForStarted(5000)) {
        qDebug() << "✓ PupilTracker Demo started successfully with QProcess!";
        
        // Cerrar splash después de 3 segundos
        QTimer::singleShot(3000, [=]() {
            if (m_loadingSplash) {
                m_loadingSplash->close();
                m_loadingSplash->deleteLater();
                m_loadingSplash = nullptr;
            }
        });
    } else {
        qWarning() << "❌ QProcess failed to start:" << process->errorString();
        
        // Cerrar splash en caso de error
        if (m_loadingSplash) {
            m_loadingSplash->close();
            m_loadingSplash->deleteLater();
            m_loadingSplash = nullptr;
        }
        
        QMessageBox::critical(this, "Launch Error", 
            QString("Failed to start PupilTracker Demo:\n%1\n\nTry running it manually from:\n%2").arg(process->errorString(), fullPath));
        process->deleteLater();
    }
}

void OculoxLauncher::launchEyeFallRisk()
{
    QString execPath = findExecutablePath("eye_fall_risk", "EyeFallRisk.exe");
    
    // Also try original project location
    if (execPath.isEmpty()) {
        execPath = findExecutablePath("../EyeFallRisk", "EyeFallRisk.exe");
    }
    
    if (execPath.isEmpty()) {
        QMessageBox::warning(this, "Launch Error", 
            "Could not find EyeFallRisk.exe\n\n"
            "Please ensure the EyeFallRisk application is compiled and available.");
        return;
    }
    
    // Kill any existing process
    if (m_currentProcess && m_currentProcess->state() != QProcess::NotRunning) {
        m_currentProcess->kill();
        m_currentProcess->waitForFinished(3000);
    }
    
    m_currentProcess = new QProcess(this);
    m_currentProcess->start(execPath);
    
    if (!m_currentProcess->waitForStarted(5000)) {
        QMessageBox::critical(this, "Launch Error", 
            "Failed to start EyeFallRisk:\n" + m_currentProcess->errorString());
        delete m_currentProcess;
        m_currentProcess = nullptr;
    } else {
        qDebug() << "EyeFallRisk launched successfully";
        // Minimize launcher when application starts
        showMinimized();
    }
}

void OculoxLauncher::exitApplication()
{
    // Kill any running processes before exiting
    if (m_currentProcess && m_currentProcess->state() != QProcess::NotRunning) {
        m_currentProcess->kill();
        m_currentProcess->waitForFinished(3000);
    }
    
    QApplication::quit();
}

void OculoxLauncher::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        exitApplication();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}