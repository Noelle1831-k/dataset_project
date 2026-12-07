#include "app.hpp"

namespace drift {

void recordAdd(Session &session, const std::string &carId) {
    Action action{};
    action.kind = ACT_ADD;
    action.id = carId;
    session.history.push_back(action);
}

void recordTune(Session &session, const std::string &carId, const Car &oldCar) {
    Action action{};
    action.kind = ACT_TUNE;
    action.id = carId;
    action.oldCar = oldCar;
    session.history.push_back(action);
}

void recordDelete(Session &session, const std::string &carId, const Car &car, const std::vector<Run> &runs) {
    Action action{};
    action.kind = ACT_DELETE;
    action.id = carId;
    action.oldCar = car;
    action.removed = runs;
    session.history.push_back(action);
}

void recordRun(Session &session, const std::string &runId) {
    Action action{};
    action.kind = ACT_RUN;
    action.runId = runId;
    session.history.push_back(action);
}

void clearHistory(Session &session) {
    session.history.clear();
}

int undo(Session &session, int steps) {
    int count = steps;
    if (count > static_cast<int>(session.history.size())) {
        count = static_cast<int>(session.history.size());
    }
    for (int index = 0; index < count; ++index) {
        Action action = session.history.back();
        session.history.pop_back();
        if (action.kind == ACT_ADD) {
            Car car{"", 0, 0, 0};
            std::vector<Run> discarded;
            removeCar(session, action.id, car, discarded);
        } else if (action.kind == ACT_TUNE) {
            putCar(session, action.oldCar);
        } else if (action.kind == ACT_DELETE) {
            restoreCar(session, action.oldCar, action.removed);
        } else if (action.kind == ACT_RUN) {
            removeRun(session, action.runId);
        }
    }
    return count;
}

}  // namespace drift
