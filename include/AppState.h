#ifndef APP_STATE_H
#define APP_STATE_H

#include "Tracker.h"
#include <string>

namespace AppState {
    Tracker& GetTracker();
    void Initialize(const std::string& file);
}

#endif
