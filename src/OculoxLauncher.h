#ifndef OCULOXLAUNCHER_H
#define OCULOXLAUNCHER_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QApplication>
#include <QScreen>
#include <QProcess>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QKeyEvent>
#include <QTimer>
#include <QProgressBar>
#include <QDialog>

class OculoxLauncher : public QMainWindow
{
    Q_OBJECT

public:
    OculoxLauncher(QWidget *parent = nullptr);
    ~OculoxLauncher();

private slots:
    void launchPupilTracker();
    void launchEyeFallRisk();
    void exitApplication();

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void setupUI();
    void centerWindow();
    QString findExecutablePath(const QString& relativePath, const QString& executableName);
    void showLoadingSplash(const QString& appName);
    
    // UI Components
    QWidget* m_centralWidget;
    QPushButton* m_pupilTrackerButton;
    QPushButton* m_eyeFallRiskButton;
    QPushButton* m_exitButton;
    QLabel* m_titleLabel;
    QLabel* m_subtitleLabel;
    QLabel* m_footerLabel;
    QDialog* m_loadingSplash;
    
    // Process management
    QProcess* m_currentProcess;
};

#endif // OCULOXLAUNCHER_H