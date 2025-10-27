#pragma once

#include "pupil_detection.h"
#include "stimuli_controller.h"
#include <vector>

/**
 * @brief Basic metrics structure for MVP
 */
struct OculomotorMetrics {
    double latencyMs;           ///< Average latency in milliseconds
    double driftPx;             ///< Average drift in pixels
    double averageDiameter;     ///< Average pupil diameter
    int totalSamples;           ///< Total number of samples
    double confidenceAvg;       ///< Average confidence
    
    OculomotorMetrics() : latencyMs(0.0), driftPx(0.0), averageDiameter(0.0), 
                         totalSamples(0), confidenceAvg(0.0) {}
};

/**
 * @brief Risk categories for fall assessment
 */
enum class RiskCategory {
    LOW_RISK = 0,
    MODERATE_RISK = 1,
    HIGH_RISK = 2
};

/**
 * @brief Basic analyzer for pupil and stimulus data (MVP version)
 */
class OculomotorAnalyzer {
public:
    OculomotorAnalyzer() = default;
    
    /**
     * @brief Analyze pupil and stimulus data to calculate metrics
     * @param pupilData Vector of pupil detection data
     * @param stimulusData Vector of stimulus events
     * @return Calculated metrics
     */
    OculomotorMetrics analyze(const std::vector<PupilData>& pupilData,
                             const std::vector<StimulusEvent>& stimulusData);
};

/**
 * @brief Basic risk score calculator (MVP version)
 */
class RiskScore {
public:
    /**
     * @brief Calculate risk category based on metrics
     * @param metrics Calculated oculomotor metrics
     * @return Risk category
     */
    static RiskCategory calculate(const OculomotorMetrics& metrics);
};