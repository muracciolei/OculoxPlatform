#include "stimuli_controller.h"

StimuliController::StimuliController(int width, int height) {
    positions = {QPoint(width/4, height/4), QPoint(3*width/4, height/4),
                 QPoint(width/4, 3*height/4), QPoint(3*width/4, 3*height/4),
                 QPoint(width/2, height/4), QPoint(width/2, 3*height/4)}; // Added center positions
    currentIndex = 0;
    intervalMs = 2000; // 2 seconds
}

void StimuliController::startTest() {
    currentIndex = 0;
    lastMove = std::chrono::steady_clock::now();
}

void StimuliController::updateStimulus() {
    auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastMove).count() > intervalMs) {
        currentIndex = (currentIndex + 1) % positions.size();
        lastMove = now;
    }
}

StimulusEvent StimuliController::getCurrentStimulus() {
    double timestamp = std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
    return {positions[currentIndex], timestamp};
}