#include "AppState.h"
#include <memory>
#include <stdexcept>

namespace {
    std::unique_ptr<Tracker> tracker;
}

namespace AppState {
    Tracker& GetTracker() {
        if (!tracker) {
            throw std::runtime_error("Tracker not found.");
        }

        return *tracker;
    }
    
    void Initialize(const std::string& file) {
        tracker = std::make_unique<Tracker>(file);
    }
}