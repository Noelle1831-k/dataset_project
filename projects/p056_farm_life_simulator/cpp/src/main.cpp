#include "app.hpp"

#include <iostream>
#include <sstream>

using namespace std;

void printState(const Farm &farm, const History &history) {
    ostringstream first;
    first << "STATE day=" << farm.day << " season=" << SEASON_NAMES[farm.season]
          << " weather=" << WEATHER_NAMES[farm.day % NUM_WEATHERS]
          << " cash=" << farm.cash << " energy=" << farm.energy
          << " xp=" << farm.xp << " level=" << farmLevel(farm);
    long long animalUnits = 0;
    for (size_t i = 0; i < farm.animals.size(); i += 1) {
        animalUnits += farm.animals[i].qty;
    }
    ostringstream second;
    second << "FARM crops=" << farm.crops.size() << " animals=" << animalUnits;
    ostringstream third;
    third << "GOODS";
    for (int good = 0; good < NUM_GOODS; good += 1) {
        third << " " << GOOD_NAMES[good] << "=" << farm.stock[good];
    }
    ostringstream fourth;
    fourth << "HISTORY depth=" << historyDepth(history);
    cout << first.str() << "\n" << second.str() << "\n" << third.str()
         << "\n" << fourth.str() << "\n";
}

void printLines(const vector<string> &lines) {
    for (size_t i = 0; i < lines.size(); i += 1) {
        cout << lines[i] << "\n";
    }
}

void runQuery(const Farm &farm, const vector<string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        cout << "ERR ARGS\n";
        return;
    }
    string category = upperText(tokens[1]);
    string mode = tokens.size() == 3 ? upperText(tokens[2]) : "";
    if (category == "CROPS") {
        if (!mode.empty() && mode != "READY" && mode != "GROWING") {
            cout << "ERR ARGS\n";
            return;
        }
        printLines(queryCrops(farm, mode));
    } else if (category == "ANIMALS") {
        if (!mode.empty() && mode != "YOUNG" && mode != "PRODUCING") {
            cout << "ERR ARGS\n";
            return;
        }
        printLines(queryAnimals(farm, mode));
    } else if (category == "INVENTORY") {
        if (!mode.empty()) {
            cout << "ERR ARGS\n";
            return;
        }
        printLines(queryInventory(farm));
    } else if (category == "MARKET") {
        if (!mode.empty()) {
            cout << "ERR ARGS\n";
            return;
        }
        printLines(queryMarket(farm));
    } else {
        cout << "ERR UNKNOWN\n";
    }
}

bool processCommand(Farm &farm, History &history, const vector<string> &tokens) {
    string cmd = upperText(tokens[0]);
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        if (tokens.size() != 4) {
            cout << "ERR ARGS\n";
            return true;
        }
        long long cash = 0;
        long long energy = 0;
        bool cashOk = parseInteger(tokens[1], cash);
        bool energyOk = parseInteger(tokens[2], energy);
        int season = indexIn(SEASON_NAMES, NUM_SEASONS, tokens[3]);
        if (!cashOk || !energyOk || cash < 0 || energy < 0 || season < 0) {
            cout << "ERR ARGS\n";
            return true;
        }
        farm = Farm(cash, energy, season);
        historyClear(history);
        ostringstream out;
        out << "OK INIT day=0 cash=" << cash << " energy=" << energy
            << " season=" << SEASON_NAMES[season];
        cout << out.str() << "\n";
        return true;
    }
    if (farm.day < 0) {
        cout << "ERR NO_INIT\n";
        return true;
    }
    if (cmd == "PLANT") {
        if (tokens.size() != 3) {
            cout << "ERR ARGS\n";
        } else {
            long long qty = 0;
            bool parsed = parseInteger(tokens[2], qty);
            int kind = indexIn(CROP_NAMES, NUM_CROPS, tokens[1]);
            if (!parsed || kind < 0) {
                cout << "ERR ARGS\n";
            } else {
                Farm before = farm;
                string message;
                bool ok = plant(farm, kind, qty, message);
                if (ok) {
                    historyPush(history, before);
                }
                cout << message << "\n";
            }
        }
    } else if (cmd == "STEP") {
        if (tokens.size() != 2) {
            cout << "ERR ARGS\n";
        } else {
            long long days = 0;
            bool parsed = parseInteger(tokens[1], days);
            if (!parsed) {
                cout << "ERR ARGS\n";
            } else {
                Farm before = farm;
                string message;
                bool ok = step(farm, days, message);
                if (ok) {
                    historyPush(history, before);
                }
                cout << message << "\n";
            }
        }
    } else if (cmd == "HARVEST") {
        if (tokens.size() != 2) {
            cout << "ERR ARGS\n";
        } else {
            long long cropId = 0;
            bool parsed = parseInteger(tokens[1], cropId);
            if (!parsed) {
                cout << "ERR ARGS\n";
            } else {
                Farm before = farm;
                string message;
                bool ok = harvest(farm, cropId, message);
                if (ok) {
                    historyPush(history, before);
                }
                cout << message << "\n";
            }
        }
    } else if (cmd == "BUY") {
        if (tokens.size() != 3) {
            cout << "ERR ARGS\n";
        } else {
            long long qty = 0;
            bool parsed = parseInteger(tokens[2], qty);
            int kind = indexIn(ANIMAL_NAMES, NUM_ANIMALS, tokens[1]);
            if (!parsed || kind < 0) {
                cout << "ERR ARGS\n";
            } else {
                Farm before = farm;
                string message;
                bool ok = buy(farm, kind, qty, message);
                if (ok) {
                    historyPush(history, before);
                }
                cout << message << "\n";
            }
        }
    } else if (cmd == "SELL") {
        if (tokens.size() != 3) {
            cout << "ERR ARGS\n";
        } else {
            long long qty = 0;
            bool parsed = parseInteger(tokens[2], qty);
            int good = indexIn(GOOD_NAMES, NUM_GOODS, tokens[1]);
            if (!parsed || good < 0) {
                cout << "ERR ARGS\n";
            } else {
                Farm before = farm;
                string message;
                bool ok = sell(farm, good, qty, message);
                if (ok) {
                    historyPush(history, before);
                }
                cout << message << "\n";
            }
        }
    } else if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            cout << "ERR ARGS\n";
        } else if (!historyUndo(history, farm)) {
            cout << "ERR NO_HISTORY\n";
        } else {
            ostringstream out;
            out << "OK UNDO day=" << farm.day << " cash=" << farm.cash
                << " energy=" << farm.energy;
            cout << out.str() << "\n";
        }
    } else if (cmd == "STATE") {
        if (tokens.size() != 1) {
            cout << "ERR ARGS\n";
        } else {
            printState(farm, history);
        }
    } else if (cmd == "QUERY") {
        runQuery(farm, tokens);
    } else if (cmd == "STATS") {
        if (tokens.size() != 1) {
            cout << "ERR ARGS\n";
        } else {
            printLines(statsText(farm));
            printLines(rankLines(farm));
        }
    } else {
        cout << "ERR UNKNOWN\n";
    }
    return true;
}

int main() {
    Farm farm;
    farm.day = -1;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!processCommand(farm, history, tokens)) {
            break;
        }
    }
    return 0;
}
