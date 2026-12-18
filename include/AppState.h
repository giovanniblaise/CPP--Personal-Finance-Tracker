#ifndef APP_STATE_H
#define APP_STATE_H

#include "Database.h"
#include "Tracker.h"

namespace AppState {
Tracker& GetTracker();
Database* GetDatabase();
void Initialize(Database& database);
}

#endif
