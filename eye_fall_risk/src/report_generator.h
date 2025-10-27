#pragma once

#include "pupil_detection.h"
#include "stimuli_controller.h"
#include "oculomotor_analyzer.h"
#include <QString>
#include <vector>

/**
 * @brief Simple CSV export functionality for MVP
 */
class ReportGenerator {
public:
    /**
     * @brief Export pupil and stimulus data to CSV file
     * @param pupilData Vector of pupil detection data
     * @param stimulusData Vector of stimulus events
     * @param metrics Calculated oculomotor metrics
     * @param fileName Output CSV file path
     * @return true if export was successful
     */
    static bool exportCSV(const std::vector<PupilData>& pupilData,
                         const std::vector<StimulusEvent>& stimulusData,
                         const OculomotorMetrics& metrics,
                         const QString& fileName);

private:
    /**
     * @brief Format timestamp for CSV output
     * @param timestamp Timestamp in milliseconds
     * @return Formatted timestamp string
     */
    static QString formatTimestamp(qint64 timestamp);
};