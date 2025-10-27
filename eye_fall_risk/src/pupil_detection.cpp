#include "pupil_detection.h"
#include <QDateTime>
#include <QDebug>
#include <QRandomGenerator>
#include <cmath>

PupilDetection::PupilDetection(QObject* parent)
    : QObject(parent)
    , m_simulationMode(false)  // Start with real detection for camera mode
    , m_simulationPhase(0.0)
    , m_startTime(QDateTime::currentMSecsSinceEpoch())
{
}

PupilDetection::~PupilDetection()
{
}

PupilData PupilDetection::detect(const cv::Mat& frame)
{
    QMutexLocker locker(&m_mutex);
    
    if (frame.empty()) {
        return PupilData(); // Return invalid data
    }
    
    PupilData result;
    
    // Check if frame looks like real camera data (not all zeros)
    cv::Scalar meanVal = cv::mean(frame);
    bool isRealFrame = (meanVal[0] > 1.0 || meanVal[1] > 1.0 || meanVal[2] > 1.0);
    
    if (isRealFrame && !m_simulationMode) {
        result = detectReal(frame);
    } else {
        // Fallback to simulation if no real frame or simulation mode enabled
        result = detectSimulated(frame);
    }
    
    m_lastDetection = result;
    
    if (result.isValid) {
        emit pupilDetected(result);
    }
    
    return result;
}

PupilData PupilDetection::getLastDetection() const
{
    QMutexLocker locker(&m_mutex);
    return m_lastDetection;
}

void PupilDetection::setSimulationMode(bool simulation)
{
    QMutexLocker locker(&m_mutex);
    m_simulationMode = simulation;
    qDebug() << "Pupil detection mode:" << (simulation ? "Simulation" : "Real");
}

bool PupilDetection::isSimulationMode() const
{
    QMutexLocker locker(&m_mutex);
    return m_simulationMode;
}

PupilData PupilDetection::detectSimulated(const cv::Mat& frame)
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    
    // Create realistic simulation
    double elapsedSeconds = (currentTime - m_startTime) / 1000.0;
    
    // Simulate pupil movement and size changes
    double baseDiameter = 45.0; // Base pupil size
    double sizeVariation = 10.0 * sin(elapsedSeconds * 0.5); // Slow size changes
    double diameter = baseDiameter + sizeVariation;
    
    // Add some noise
    double noise = (QRandomGenerator::global()->generateDouble() - 0.5) * 4.0;
    diameter += noise;
    
    // Ensure reasonable bounds
    diameter = qBound(20.0, diameter, 80.0);
    
    // Simulate pupil position (center of image with slight movement)
    double centerX = frame.cols / 2.0;
    double centerY = frame.rows / 2.0;
    
    // Add slight movement simulation
    double movementX = 15.0 * sin(elapsedSeconds * 0.3);
    double movementY = 10.0 * cos(elapsedSeconds * 0.4);
    
    centerX += movementX;
    centerY += movementY;
    
    // Ensure position is within frame bounds
    centerX = qBound(diameter/2, centerX, frame.cols - diameter/2);
    centerY = qBound(diameter/2, centerY, frame.rows - diameter/2);
    
    // High confidence for simulation
    double confidence = 0.85 + 0.15 * QRandomGenerator::global()->generateDouble();
    
    return PupilData(diameter, QPointF(centerX, centerY), confidence, currentTime, true);
}

PupilData PupilDetection::detectReal(const cv::Mat& frame)
{
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    
    try {
        // Convert to grayscale
        cv::Mat gray;
        if (frame.channels() == 3) {
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        } else {
            gray = frame.clone();
        }
        
        // Apply histogram equalization to improve contrast
        cv::Mat equalized;
        cv::equalizeHist(gray, equalized);
        
        // Apply Gaussian blur to reduce noise
        cv::Mat blurred;
        cv::GaussianBlur(equalized, blurred, cv::Size(5, 5), 1.5);
        
        // Method 1: Try HoughCircles for circular detection
        std::vector<cv::Vec3f> circles;
        cv::HoughCircles(blurred, circles, cv::HOUGH_GRADIENT, 1,
                        gray.rows/16,  // min distance between circles
                        50, 30,        // Canny edge thresholds  
                        5, 50);        // min and max radius (adjusted for typical pupil size)
        
        // Method 2: Try contour-based detection if HoughCircles fails
        std::vector<std::vector<cv::Point>> contours;
        cv::Mat binary;
        
        if (circles.empty()) {
            // Use adaptive threshold for better edge detection
            cv::adaptiveThreshold(blurred, binary, 255, cv::ADAPTIVE_THRESH_GAUSSIAN_C, 
                                cv::THRESH_BINARY_INV, 11, 2);
            
            // Morphological operations to clean up
            cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(3, 3));
            cv::morphologyEx(binary, binary, cv::MORPH_CLOSE, kernel);
            cv::morphologyEx(binary, binary, cv::MORPH_OPEN, kernel);
            
            // Find contours
            cv::findContours(binary, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        }
        
        // Process HoughCircles results
        if (!circles.empty()) {
            // Find the best circle (largest, most centered)
            cv::Vec3f bestCircle = circles[0];
            double bestScore = 0;
            
            for (const auto& circle : circles) {
                double x = circle[0];
                double y = circle[1];
                double radius = circle[2];
                
                // Score based on size and position (prefer centered, medium-sized circles)
                double centerX = frame.cols / 2.0;
                double centerY = frame.rows / 2.0;
                double distFromCenter = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2));
                double maxDist = sqrt(pow(centerX, 2) + pow(centerY, 2));
                
                // Prefer circles that are reasonably sized and not too far from center
                double sizeScore = (radius >= 5 && radius <= 50) ? 1.0 : 0.0;
                double positionScore = 1.0 - (distFromCenter / maxDist);
                double radiusScore = 1.0 - abs(radius - 20.0) / 30.0; // Prefer ~20px radius
                
                double score = sizeScore * 0.4 + positionScore * 0.3 + radiusScore * 0.3;
                
                if (score > bestScore) {
                    bestScore = score;
                    bestCircle = circle;
                }
            }
            
            if (bestScore > 0.3) { // Threshold for acceptable detection
                double diameter = bestCircle[2] * 2;
                QPointF center(bestCircle[0], bestCircle[1]);
                double confidence = qBound(0.4, bestScore, 0.95);
                
                qDebug() << "Pupil detected via HoughCircles at" << center 
                         << "diameter:" << diameter << "confidence:" << confidence;
                
                return PupilData(diameter, center, confidence, currentTime, true);
            }
        }
        
        // Process contour results if HoughCircles failed
        if (!contours.empty()) {
            for (const auto& contour : contours) {
                double area = cv::contourArea(contour);
                
                // Filter by area (reasonable pupil size)
                if (area < 50 || area > 2000) continue;
                
                // Check if contour is roughly circular
                double perimeter = cv::arcLength(contour, true);
                double circularity = 4 * CV_PI * area / (perimeter * perimeter);
                
                if (circularity > 0.4) { // Reasonably circular
                    // Find center and radius
                    cv::Point2f center;
                    float radius;
                    cv::minEnclosingCircle(contour, center, radius);
                    
                    if (radius >= 5 && radius <= 50) { // Reasonable size
                        double diameter = radius * 2;
                        double confidence = qBound(0.3, circularity, 0.8);
                        
                        qDebug() << "Pupil detected via contours at" << QPointF(center.x, center.y) 
                                 << "diameter:" << diameter << "confidence:" << confidence;
                        
                        return PupilData(diameter, QPointF(center.x, center.y), confidence, currentTime, true);
                    }
                }
            }
        }
        
        // If no detection, return invalid data
        qDebug() << "No pupil detected in real frame";
        return PupilData();
        
    } catch (const cv::Exception& e) {
        qDebug() << "OpenCV exception in pupil detection:" << e.what();
        return PupilData();
    } catch (const std::exception& e) {
        qDebug() << "Standard exception in pupil detection:" << e.what();
        return PupilData();
    } catch (...) {
        qDebug() << "Unknown exception in pupil detection";
        return PupilData();
    }
}