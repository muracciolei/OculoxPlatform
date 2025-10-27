#pragma once

#include <QObject>
#include <QPointF>
#include <QRect>
#include <QMutex>
#include <opencv2/opencv.hpp>

/**
 * @brief Structure to store pupil detection data
 */
struct PupilData
{
    double diameter;           ///< Pupil diameter in pixels
    QPointF center;           ///< Pupil center in image coordinates
    double confidence;        ///< Detection confidence (0.0 - 1.0)
    qint64 timestamp;         ///< Capture timestamp
    bool isValid;             ///< true if detection is valid
    
    PupilData() : diameter(0.0), confidence(0.0), timestamp(0), isValid(false) {}
    
    PupilData(double d, const QPointF& c, double conf, qint64 ts, bool valid = true)
        : diameter(d), center(c), confidence(conf), timestamp(ts), isValid(valid) {}
};

/**
 * @brief Simplified pupil detection for EyeFallRisk MVP
 * 
 * Based on PupilTracker but simplified for MVP requirements.
 * Uses simulation by default, can be extended later for real detection.
 */
class PupilDetection : public QObject
{
    Q_OBJECT

public:
    explicit PupilDetection(QObject* parent = nullptr);
    ~PupilDetection();
    
    /**
     * @brief Detect pupil in frame
     * @param frame Input frame from camera
     * @return PupilData with detection results
     */
    PupilData detect(const cv::Mat& frame);
    
    /**
     * @brief Get last detection result
     * @return Last PupilData detected
     */
    PupilData getLastDetection() const;
    
    /**
     * @brief Set detection mode
     * @param simulation true for simulation mode, false for real detection
     */
    void setSimulationMode(bool simulation);
    
    /**
     * @brief Check if simulation mode is active
     * @return true if in simulation mode
     */
    bool isSimulationMode() const;

signals:
    /**
     * @brief Emitted when pupil is detected
     * @param data Detection data
     */
    void pupilDetected(const PupilData& data);

private:
    /**
     * @brief Generate simulated pupil data
     * @param frame Input frame (used for image size)
     * @return Simulated PupilData
     */
    PupilData detectSimulated(const cv::Mat& frame);
    
    /**
     * @brief Real pupil detection using OpenCV (simplified)
     * @param frame Input frame
     * @return Real PupilData
     */
    PupilData detectReal(const cv::Mat& frame);

    mutable QMutex m_mutex;             ///< Mutex for thread safety
    PupilData m_lastDetection;          ///< Last detection result
    bool m_simulationMode;              ///< Simulation mode flag
    double m_simulationPhase;           ///< Simulation phase for movement
    qint64 m_startTime;                 ///< Start time for simulation
};