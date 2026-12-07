#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace {
struct RankedOption {
    Vehicle vehicle;
    int score;
    int distance;
};

struct TripOption {
    Vehicle vehicle;
    int cost;
    int eta;
    int walk;
    int ride;
};

int mode_speed(const string &mode) {
    if (mode == "train") {
        return 50;
    }
    if (mode == "taxi") {
        return 35;
    }
    return 20;
}

int mode_wait(const string &mode) {
    if (mode == "train") {
        return 4;
    }
    if (mode == "taxi") {
        return 1;
    }
    return 6;
}
}

string rank_command(Store &store, const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    int xpos = 0;
    int ypos = 0;
    if (!parse_int(args[0], 10000, xpos) || !parse_int(args[1], 10000, ypos)) {
        return "ERR ARG";
    }
    const string &mode = args[2];
    if (!valid_mode(mode, true)) {
        return "ERR MODE";
    }
    int limit = 0;
    if (!parse_int(args[3], 50, limit) || limit < 1) {
        return "ERR ARG";
    }
    vector<RankedOption> options;
    vector<Vehicle> candidates = filter_mode(store, mode);
    for (const Vehicle &vehicle : candidates) {
        int distance = integer_sqrt(squared_distance(vehicle, xpos, ypos));
        RankedOption option{vehicle, vehicle.fare + 2 * distance, distance};
        options.push_back(option);
    }
    sort(options.begin(), options.end(), [](const RankedOption &left, const RankedOption &right) {
        if (left.score != right.score) {
            return left.score < right.score;
        }
        if (left.vehicle.fare != right.vehicle.fare) {
            return left.vehicle.fare < right.vehicle.fare;
        }
        return left.vehicle.id < right.vehicle.id;
    });
    int selected = min(limit, static_cast<int>(options.size()));
    ostringstream out;
    out << "RANK " << selected;
    for (int index = 0; index < selected; index += 1) {
        const RankedOption &item = options[index];
        out << "\n" << item.vehicle.id << " " << item.vehicle.mode << " " << item.vehicle.line
            << " " << item.score << " " << item.vehicle.fare << " " << item.distance
            << " " << item.vehicle.capacity;
    }
    return out.str();
}

string trip_command(Store &store, const vector<string> &args) {
    if (args.size() != 6) {
        return "ERR SYNTAX";
    }
    int sx = 0;
    int sy = 0;
    int dx = 0;
    int dy = 0;
    if (!parse_int(args[0], 10000, sx) || !parse_int(args[1], 10000, sy)) {
        return "ERR ARG";
    }
    if (!parse_int(args[2], 10000, dx) || !parse_int(args[3], 10000, dy)) {
        return "ERR ARG";
    }
    const string &mode = args[4];
    if (!valid_mode(mode, true)) {
        return "ERR MODE";
    }
    int budget = 0;
    if (!parse_int(args[5], 1000000, budget)) {
        return "ERR ARG";
    }
    vector<TripOption> options;
    vector<Vehicle> candidates = filter_mode(store, mode);
    for (const Vehicle &vehicle : candidates) {
        int walk = manhattan_distance(vehicle.x, vehicle.y, sx, sy);
        int ride = manhattan_distance(vehicle.x, vehicle.y, dx, dy);
        int cost = vehicle.fare + 3 * walk + 5 * ride;
        if (cost > budget) {
            continue;
        }
        int eta = 3 * walk + (12 * ride) / mode_speed(vehicle.mode) + mode_wait(vehicle.mode);
        TripOption option{vehicle, cost, eta, walk, ride};
        options.push_back(option);
    }
    sort(options.begin(), options.end(), [](const TripOption &left, const TripOption &right) {
        if (left.cost != right.cost) {
            return left.cost < right.cost;
        }
        if (left.eta != right.eta) {
            return left.eta < right.eta;
        }
        return left.vehicle.id < right.vehicle.id;
    });
    int selected = min(3, static_cast<int>(options.size()));
    if (selected == 0) {
        return "NO_ROUTE";
    }
    ostringstream out;
    out << "TRIP " << selected;
    for (int index = 0; index < selected; index += 1) {
        const TripOption &item = options[index];
        out << "\n" << item.vehicle.id << " " << item.vehicle.mode << " " << item.vehicle.line
            << " " << item.cost << " " << item.eta << " " << item.walk << " " << item.ride;
    }
    return out.str();
}
