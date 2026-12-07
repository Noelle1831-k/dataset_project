#include "app.hpp"

using namespace std;
using namespace drift;

bool dispatch(const vector<string> &parts, Session &session) {
    const string &command = parts[0];
    if (command == "INIT") {
        int track = 0;
        int level = 0;
        if (parts.size() != 3 || !parseBounded(parts[1], 1000, 9000, track)
            || !parseBounded(parts[2], 1, 5, level)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        session = newSession(track, level);
        cout << "OK INIT\n";
        return true;
    }
    if (command == "QUIT") {
        return false;
    }
    if (!session.initialized) {
        cout << "ERR NO_INIT\n";
        return true;
    }
    if (command == "ADD") {
        int power = 0;
        int grip = 0;
        int weight = 0;
        if (parts.size() != 5 || !validId(parts[1])
            || !parseBounded(parts[2], 100, 900, power)
            || !parseBounded(parts[3], 100, 900, grip)
            || !parseBounded(parts[4], 800, 2000, weight)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        cout << addCar(session, parts[1], power, grip, weight) << "\n";
        return true;
    }
    if (command == "TUNE") {
        int power = 0;
        int grip = 0;
        int weight = 0;
        if (parts.size() != 5 || !validId(parts[1])
            || !parseBounded(parts[2], 100, 900, power)
            || !parseBounded(parts[3], 100, 900, grip)
            || !parseBounded(parts[4], 800, 2000, weight)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        cout << tuneCar(session, parts[1], power, grip, weight) << "\n";
        return true;
    }
    if (command == "DEL") {
        if (parts.size() != 2 || !validId(parts[1])) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        cout << deleteCar(session, parts[1]) << "\n";
        return true;
    }
    if (command == "RUN") {
        if (parts.size() < 3 || parts.size() > 7 || !validId(parts[1]) || !validId(parts[2])) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        vector<int> angles;
        for (size_t index = 3; index < parts.size(); ++index) {
            int angle = 0;
            if (!parseBounded(parts[index], -180, 180, angle) || angle == 0) {
                cout << "ERR BAD_ARGS\n";
                return true;
            }
            angles.push_back(angle);
        }
        cout << runDrift(session, parts[1], parts[2], angles) << "\n";
        return true;
    }
    if (command == "UNDO") {
        int steps = 0;
        if (parts.size() != 2 || !parseBounded(parts[1], 1, 100, steps)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        cout << "OK UNDO " << undo(session, steps) << "\n";
        return true;
    }
    if (command == "TOP") {
        int limit = 0;
        int minimum = 0;
        if (parts.size() != 2 && parts.size() != 3) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        if (!parseBounded(parts[1], 1, 100, limit)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        if (parts.size() == 3 && !parseBounded(parts[2], 0, 1000000, minimum)) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        const vector<string> lines = topLines(session, limit, minimum);
        for (const string &line : lines) {
            cout << line << "\n";
        }
        return true;
    }
    if (command == "STATS") {
        if (parts.size() != 1) {
            cout << "ERR BAD_ARGS\n";
            return true;
        }
        cout << statsLine(session) << "\n";
        return true;
    }
    cout << "ERR UNKNOWN_CMD\n";
    return true;
}

int main() {
    Session session;
    session.trackGrip = 0;
    session.difficulty = 0;
    session.initialized = false;
    string line;
    while (getline(cin, line)) {
        const vector<string> parts = splitLine(line);
        if (parts.empty()) {
            continue;
        }
        if (!dispatch(parts, session)) {
            break;
        }
    }
    return 0;
}
