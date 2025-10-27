#include "oculomotor_analyzer.h"
#include <QDebug>
#include <algorithm>
#include <numeric>

OculomotorMetrics OculomotorAnalyzer::analyze(const std::vector<PupilData>& pupilData,
                                             const std::vector<StimulusEvent>& stimulusData)
{
    OculomotorMetrics metrics;
    
    if (pupilData.empty() || stimulusData.empty()) {
        qDebug() << "No data to analyze";
        return metrics;
    }
    
    // Filter valid pupil data
    std::vector<PupilData> validData;
    std::copy_if(pupilData.begin(), pupilData.end(), std::back_inserter(validData),
                [](const PupilData& data) { return data.isValid && data.confidence > 0.3; });
    
    if (validData.empty()) {
        qDebug() << "No valid pupil data found";
        return metrics;
    }
    
    metrics.totalSamples = static_cast<int>(validData.size());
    
    // Calculate average diameter
    double diameterSum = std::accumulate(validData.begin(), validData.end(), 0.0,
                                       [](double sum, const PupilData& data) {
                                           return sum + data.diameter;
                                       });
    metrics.averageDiameter = diameterSum / validData.size();
    
    // Calculate average confidence
    double confidenceSum = std::accumulate(validData.begin(), validData.end(), 0.0,
                                         [](double sum, const PupilData& data) {
                                             return sum + data.confidence;
                                         });
    metrics.confidenceAvg = confidenceSum / validData.size();
    
    // Simple latency calculation (time between stimulus change and pupil response)
    double totalLatency = 0.0;
    int latencyCount = 0;
    
    for (size_t i = 1; i < stimulusData.size() && i < validData.size(); ++i) {
        double stimulusTime = stimulusData[i].timestamp;
        double pupilTime = validData[i].timestamp / 1000.0; // Convert ms to seconds
        
        if (pupilTime > stimulusTime) {
            totalLatency += (pupilTime - stimulusTime) * 1000.0; // Convert to ms
            latencyCount++;
        }
    }
    
    if (latencyCount > 0) {
        metrics.latencyMs = totalLatency / latencyCount;
    }
    
    // Simple drift calculation (distance between expected and actual position)
    double totalDrift = 0.0;
    int driftCount = 0;
    
    for (size_t i = 0; i < std::min(stimulusData.size(), validData.size()); ++i) {
        QPointF expectedPos(stimulusData[i].position);
        QPointF actualPos = validData[i].center;
        
        double distance = sqrt(pow(expectedPos.x() - actualPos.x(), 2) + 
                             pow(expectedPos.y() - actualPos.y(), 2));
        totalDrift += distance;
        driftCount++;
    }
    
    if (driftCount > 0) {
        metrics.driftPx = totalDrift / driftCount;
    }
    
    qDebug() << "Analysis complete - Samples:" << metrics.totalSamples 
             << "Avg Diameter:" << metrics.averageDiameter
             << "Latency:" << metrics.latencyMs << "ms"
             << "Drift:" << metrics.driftPx << "px";
    
    return metrics;
}

RiskCategory RiskScore::calculate(const OculomotorMetrics& metrics)
{
    // Simple risk assessment based on latency and drift
    // These thresholds are placeholder values for MVP
    
    double riskScore = 0.0;
    
    // Latency factor (higher latency = higher risk)
    if (metrics.latencyMs > 500) {
        riskScore += 2.0;
    } else if (metrics.latencyMs > 300) {
        riskScore += 1.0;
    }
    
    // Drift factor (higher drift = higher risk)
    if (metrics.driftPx > 50) {
        riskScore += 2.0;
    } else if (metrics.driftPx > 25) {
        riskScore += 1.0;
    }
    
    // Confidence factor (lower confidence = higher risk)
    if (metrics.confidenceAvg < 0.5) {
        riskScore += 1.0;
    }
    
    // Sample size factor (too few samples = higher risk)
    if (metrics.totalSamples < 20) {
        riskScore += 1.0;
    }
    
    // Determine risk category
    if (riskScore >= 4.0) {
        return RiskCategory::HIGH_RISK;
    } else if (riskScore >= 2.0) {
        return RiskCategory::MODERATE_RISK;
    } else {
        return RiskCategory::LOW_RISK;
    }
}