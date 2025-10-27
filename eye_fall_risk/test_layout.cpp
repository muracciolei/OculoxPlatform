#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    QMainWindow window;
    window.showMaximized();
    window.setStyleSheet("background-color: #1e1e1e; color: white;");
    
    QWidget* centralWidget = new QWidget(&window);
    window.setCentralWidget(centralWidget);
    
    // Main horizontal layout: Left Panel | Camera | Right Panel
    QHBoxLayout* mainHorizontalLayout = new QHBoxLayout(centralWidget);
    mainHorizontalLayout->setSpacing(10);
    mainHorizontalLayout->setContentsMargins(10, 10, 10, 10);
    
    // Left panel for controls
    QWidget* leftPanel = new QWidget();
    leftPanel->setFixedWidth(200);
    leftPanel->setStyleSheet("background-color: #2b2b2b; border-radius: 8px; padding: 10px;");
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    
    // Right panel for additional controls
    QWidget* rightPanel = new QWidget();
    rightPanel->setFixedWidth(200);
    rightPanel->setStyleSheet("background-color: #2b2b2b; border-radius: 8px; padding: 10px;");
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    
    // Center area for camera
    QWidget* centerPanel = new QWidget();
    centerPanel->setStyleSheet("background-color: black; border: 2px solid #4CAF50;");
    QVBoxLayout* centerLayout = new QVBoxLayout(centerPanel);
    
    QLabel* cameraLabel = new QLabel("CÁMARA CENTRADA\n(Nueva Interfaz de Tres Paneles)");
    cameraLabel->setAlignment(Qt::AlignCenter);
    cameraLabel->setStyleSheet("color: #4CAF50; font-size: 24px; font-weight: bold;");
    centerLayout->addWidget(cameraLabel);
    
    // LEFT PANEL CONTROLS
    QLabel* leftTitle = new QLabel("Controls");
    leftTitle->setStyleSheet("color: #4CAF50; font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    leftTitle->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(leftTitle);
    
    QPushButton* startBtn = new QPushButton("Start Test");
    startBtn->setMinimumSize(160, 50);
    startBtn->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #45a049; }");
    leftLayout->addWidget(startBtn);
    
    QPushButton* stopBtn = new QPushButton("Stop Test");
    stopBtn->setMinimumSize(160, 50);
    stopBtn->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #da190b; }");
    leftLayout->addWidget(stopBtn);
    
    leftLayout->addStretch();
    
    // RIGHT PANEL CONTROLS
    QLabel* rightTitle = new QLabel("Actions");
    rightTitle->setStyleSheet("color: #4CAF50; font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    rightTitle->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(rightTitle);
    
    QPushButton* exportBtn = new QPushButton("Export CSV");
    exportBtn->setMinimumSize(160, 50);
    exportBtn->setStyleSheet("QPushButton { background-color: #008CBA; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #007B9A; }");
    rightLayout->addWidget(exportBtn);
    
    // Close button - ESTE ES EL NUEVO BOTÓN QUE PEDISTE
    QPushButton* closeBtn = new QPushButton("Close App");
    closeBtn->setMinimumSize(160, 50);
    closeBtn->setStyleSheet("QPushButton { background-color: #FF6B35; color: white; font-size: 14px; font-weight: bold; border-radius: 5px; } QPushButton:hover { background-color: #E55A2B; }");
    QObject::connect(closeBtn, &QPushButton::clicked, &app, &QApplication::quit);
    rightLayout->addWidget(closeBtn);
    
    rightLayout->addStretch();
    
    // Add panels to main layout
    mainHorizontalLayout->addWidget(leftPanel);
    mainHorizontalLayout->addWidget(centerPanel, 1);  // Camera takes remaining space
    mainHorizontalLayout->addWidget(rightPanel);
    
    window.show();
    
    return app.exec();
}