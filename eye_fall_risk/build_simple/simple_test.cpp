#include <QApplication>
#include <QDebug>
#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QMessageBox>

class SimpleTestWindow : public QMainWindow
{
    Q_OBJECT

public:
    SimpleTestWindow(QWidget* parent = nullptr) : QMainWindow(parent)
    {
        qDebug() << "Creating SimpleTestWindow...";
        
        auto* centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);
        
        auto* layout = new QVBoxLayout(centralWidget);
        
        auto* label = new QLabel("EyeFallRisk - Test Simplificado", this);
        layout->addWidget(label);
        
        auto* testBtn = new QPushButton("Test Button", this);
        connect(testBtn, &QPushButton::clicked, this, &SimpleTestWindow::testClicked);
        layout->addWidget(testBtn);
        
        setWindowTitle("EyeFallRisk - Debug Test");
        setFixedSize(400, 300);
        
        qDebug() << "SimpleTestWindow created successfully";
    }

private slots:
    void testClicked() {
        qDebug() << "Test button clicked!";
        QMessageBox::information(this, "Test", "Button works! No hanging detected.");
    }
};

#include "simple_test.moc"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "Starting simple test application...";
    qDebug() << "Qt Version:" << QT_VERSION_STR;
    
    SimpleTestWindow window;
    window.show();
    
    qDebug() << "Window shown, entering event loop...";
    
    return app.exec();
}