#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace app {

vector<string> handleCommand(HotelState &hotel, History &history, const vector<string> &tokens) {
    vector<string> out;
    string command = tokens[0];
    if (command == "INIT") {
        out.push_back(doInit(hotel, history, tokens));
        return out;
    }
    if (command == "ADDROOM") {
        out.push_back(doAddroom(hotel, history, tokens));
        return out;
    }
    if (command == "BOOK") {
        out.push_back(doBook(hotel, history, tokens));
        return out;
    }
    if (command == "CHECKIN") {
        out.push_back(doCheckin(hotel, history, tokens));
        return out;
    }
    if (command == "CHECKOUT") {
        out.push_back(doCheckout(hotel, history, tokens));
        return out;
    }
    if (command == "PRICE") {
        out.push_back(doPrice(hotel, history, tokens));
        return out;
    }
    if (command == "STAFF") {
        out.push_back(doStaff(hotel, history, tokens));
        return out;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        string label = history.undo(hotel);
        if (label.empty()) {
            out.push_back("ERR UNDO");
            return out;
        }
        out.push_back("OK undo " + label);
        return out;
    }
    if (command == "QUERY") {
        return doQuery(hotel, tokens);
    }
    if (command == "RANK") {
        return doRank(hotel, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        return doStats(hotel);
    }
    if (command == "STATE") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        return doState(hotel, history);
    }
    if (command == "HELP") {
        out.push_back("OK commands INIT ADDROOM BOOK CHECKIN CHECKOUT PRICE STAFF UNDO QUERY RANK STATS STATE");
        return out;
    }
    out.push_back("ERR CMD");
    return out;
}

}  // namespace app

int main(void) {
    app::HotelState hotel;
    app::History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = app::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = app::handleCommand(hotel, history, tokens);
        for (size_t i = 0; i < out.size(); ++i) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
