#pragma once
#include <QPoint>
#include <vector>
#include <chrono>

struct StimulusEvent {
    QPoint position;
    double timestamp; // seconds
};

class StimuliController {
public:
    StimuliController(int width, int height);
    void startTest();
    void updateStimulus();
    StimulusEvent getCurrentStimulus();

private:
    std::vector<QPoint> positions;
    int currentIndex;
    std::chrono::steady_clock::time_point lastMove;
    int intervalMs;
};