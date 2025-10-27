#include "report_generator.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>
#include <QDir>

bool ReportGenerator::exportCSV(const std::vector<PupilData>& pupilData,
                               const std::vector<StimulusEvent>& stimulusData,
                               const OculomotorMetrics& metrics,
                               const QString& fileName)
{
    QFile file(fileName);
    
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Failed to open file for writing:" << fileName;
        return false;
    }
    
    QTextStream out(&file);
    
    // Write header with metadata
    out << "# EyeFallRisk Test Results" << Qt::endl;
    out << "# Generated on: " << QDateTime::currentDateTime().toString() << Qt::endl;
    out << "# Total Samples: " << metrics.totalSamples << Qt::endl;
    out << "# Average Diameter: " << QString::number(metrics.averageDiameter, 'f', 2) << " px" << Qt::endl;
    out << "# Average Latency: " << QString::number(metrics.latencyMs, 'f', 2) << " ms" << Qt::endl;
    out << "# Average Drift: " << QString::number(metrics.driftPx, 'f', 2) << " px" << Qt::endl;
    out << "# Average Confidence: " << QString::number(metrics.confidenceAvg, 'f', 3) << Qt::endl;
    out << Qt::endl;
    
    // Write pupil data header
    out << "# Pupil Data" << Qt::endl;
    out << "Timestamp,Diameter_px,Center_X,Center_Y,Confidence,Valid" << Qt::endl;
    
    // Write pupil data
    for (const auto& data : pupilData) {
        out << formatTimestamp(data.timestamp) << ","
            << QString::number(data.diameter, 'f', 2) << ","
            << QString::number(data.center.x(), 'f', 2) << ","
            << QString::number(data.center.y(), 'f', 2) << ","
            << QString::number(data.confidence, 'f', 3) << ","
            << (data.isValid ? "1" : "0") << Qt::endl;
    }
    
    out << Qt::endl;
    
    // Write stimulus data header
    out << "# Stimulus Data" << Qt::endl;
    out << "Timestamp,Position_X,Position_Y" << Qt::endl;
    
    // Write stimulus data
    for (const auto& data : stimulusData) {
        out << QString::number(data.timestamp, 'f', 3) << ","
            << data.position.x() << ","
            << data.position.y() << Qt::endl;
    }
    
    file.close();
    
    qDebug() << "Data exported successfully to:" << fileName;
    qDebug() << "File size:" << QFileInfo(fileName).size() << "bytes";
    
    return true;
}

QString ReportGenerator::formatTimestamp(qint64 timestamp)
{
    QDateTime dateTime = QDateTime::fromMSecsSinceEpoch(timestamp);
    return dateTime.toString("yyyy-MM-dd hh:mm:ss.zzz");
}