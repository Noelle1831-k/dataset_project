#include "app.hpp"

using namespace std;

vector<string> render_rooms(const vector<Room> &rooms) {
    vector<string> lines;
    for (const Room &room : rooms) {
        lines.push_back("ROOM " + room.id + " " + to_string(room.depth) + " "
            + to_string(room.threat) + " " + to_string(room.reward) + " " + status_name(room.status));
    }
    lines.push_back("COUNT " + to_string(rooms.size()));
    return lines;
}

vector<string> query_rooms(Game &game, const vector<string> &args) {
    if (!game.ready) {
        return {"ERR STATE"};
    }
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    const string &mode = args[0];
    vector<Room> selected;
    if (mode == "ALL" && args.size() == 1) {
        selected = game.rooms;
    } else if (mode == "STATUS" && args.size() == 2) {
        string wanted = args[1];
        for (char &ch : wanted) {
            if (ch >= 'A' && ch <= 'Z') {
                ch = static_cast<char>(ch + 32);
            }
        }
        if (wanted == "all") {
            selected = game.rooms;
        } else if (valid_status(wanted)) {
            int status = STATUS_UNEXPLORED;
            if (wanted == "cleared") {
                status = STATUS_CLEARED;
            } else if (wanted == "failed") {
                status = STATUS_FAILED;
            }
            for (const Room &room : game.rooms) {
                if (room.status == status) {
                    selected.push_back(room);
                }
            }
        } else {
            return {"ERR DOMAIN"};
        }
    } else if (mode == "DEPTH" && args.size() == 3) {
        long long low = 0;
        long long high = 0;
        if (!parse_int(args[1], low) || !parse_int(args[2], high)) {
            return {"ERR SYNTAX"};
        }
        if (low < 1 || high > 100 || low > high) {
            return {"ERR DOMAIN"};
        }
        for (const Room &room : game.rooms) {
            if (low <= room.depth && room.depth <= high) {
                selected.push_back(room);
            }
        }
    } else if (mode == "PREFIX" && args.size() == 2) {
        if (!is_identifier(args[1])) {
            return {"ERR SYNTAX"};
        }
        const string &prefix = args[1];
        for (const Room &room : game.rooms) {
            if (room.id.compare(0, prefix.size(), prefix) == 0) {
                selected.push_back(room);
            }
        }
    } else {
        return {"ERR SYNTAX"};
    }
    return render_rooms(selected);
}
