#include "app.hpp"

using namespace std;
using namespace city;

bool handle(const vector<string> &tokens, RaceState &state, History &history) {
    const string &command = tokens[0];
    if (command == "INIT") {
        if (!parser::requireCount(tokens, 2)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int capacity = 0;
        if (!parser::parseBounded(tokens[1], 1, MAX_CAPACITY, capacity)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        store::resetState(state, capacity);
        history.clear();
        cout << "OK init " << capacity << endl;
        return true;
    }
    if (!state.initialized) {
        cout << "ERR STATE" << endl;
        return true;
    }
    if (command == "ADD") {
        if (!parser::requireCount(tokens, 6)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int rid = 0;
        if (!parser::parseRacerId(tokens[1], rid)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        if (!parser::validName(tokens[2])) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int speed = 0;
        int handling = 0;
        int stamina = 0;
        if (!parser::parseBounded(tokens[3], 100, 400, speed) ||
            !parser::parseBounded(tokens[4], 0, 10, handling) ||
            !parser::parseBounded(tokens[5], 0, 100, stamina)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        string code = store::canAdd(state, rid);
        if (!code.empty()) {
            cout << "ERR " << code << endl;
            return true;
        }
        history.record(state, "ADD");
        mutations::addRacer(state, rid, tokens[2], speed, handling, stamina);
        cout << "OK add " << rid << endl;
    } else if (command == "DEL") {
        if (!parser::requireCount(tokens, 2)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int rid = 0;
        if (!parser::parseRacerId(tokens[1], rid)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        if (store::findRacer(state, rid) == nullptr) {
            cout << "ERR NOTFOUND" << endl;
            return true;
        }
        history.record(state, "DEL");
        mutations::deleteRacer(state, rid);
        cout << "OK del " << rid << endl;
    } else if (command == "STEP") {
        if (!parser::requireCount(tokens, 2)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int ticks = 0;
        if (!parser::parseBounded(tokens[1], 1, 200, ticks)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        history.record(state, "STEP");
        mutations::stepRace(state, ticks);
        int leader = ranking::leaderId(state);
        int finished = ranking::finishedCount(state);
        cout << "OK step " << ticks << " finished=" << finished << " leader=";
        if (leader < 0) {
            cout << "-";
        } else {
            cout << leader;
        }
        cout << endl;
    } else if (command == "QUERY") {
        if (tokens.size() < 2) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        if (tokens[1] == "ALL") {
            int minimum = 0;
            if (tokens.size() == 3) {
                if (!parser::parseBounded(tokens[2], 0, 1000000000, minimum)) {
                    cout << "ERR ARG" << endl;
                    return true;
                }
            } else if (tokens.size() != 2) {
                cout << "ERR SYNTAX" << endl;
                return true;
            }
            query::queryAll(state, minimum);
        } else {
            if (!parser::requireCount(tokens, 2)) {
                cout << "ERR SYNTAX" << endl;
                return true;
            }
            int rid = 0;
            if (!parser::parseRacerId(tokens[1], rid)) {
                cout << "ERR ARG" << endl;
                return true;
            }
            Racer *racer = query::queryOne(state, rid);
            if (racer == nullptr) {
                cout << "ERR NOTFOUND" << endl;
            } else {
                query::printRacer(*racer);
            }
        }
    } else if (command == "RANK") {
        if (!parser::requireCount(tokens, 2)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        int limit = 0;
        if (!parser::parseBounded(tokens[1], 1, MAX_CAPACITY, limit)) {
            cout << "ERR ARG" << endl;
            return true;
        }
        ranking::printRank(state, limit);
    } else if (command == "UNDO") {
        if (!parser::requireCount(tokens, 1)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        if (history.isEmpty()) {
            cout << "ERR EMPTY" << endl;
        } else {
            string kind = history.undo(state);
            cout << "OK undo " << kind << endl;
        }
    } else if (command == "STATS") {
        if (!parser::requireCount(tokens, 1)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        analytics::printStats(state);
    } else if (command == "QUIT") {
        if (!parser::requireCount(tokens, 1)) {
            cout << "ERR SYNTAX" << endl;
            return true;
        }
        return false;
    } else {
        cout << "ERR UNKNOWN" << endl;
    }
    return true;
}

int main(void) {
    RaceState state = store::newState();
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!handle(tokens, state, history)) {
            break;
        }
    }
    return 0;
}
