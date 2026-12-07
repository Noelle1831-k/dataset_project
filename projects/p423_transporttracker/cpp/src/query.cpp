#include "app.hpp"

using namespace std;

int squared_distance(const Vehicle &vehicle, int xpos, int ypos) {
    int dx = vehicle.x - xpos;
    int dy = vehicle.y - ypos;
    return dx * dx + dy * dy;
}

int manhattan_distance(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

int integer_sqrt(int value) {
    if (value <= 0) {
        return 0;
    }
    long long low = 0;
    long long high = value;
    long long answer = 0;
    while (low <= high) {
        long long middle = low + (high - low) / 2;
        if (middle * middle <= value) {
            answer = middle;
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return static_cast<int>(answer);
}

bool matches_mode(const Vehicle &vehicle, const string &mode) {
    if (mode == "*") {
        return true;
    }
    return vehicle.mode == mode;
}

vector<Vehicle> filter_mode(Store &store, const string &mode) {
    vector<Vehicle> result;
    vector<Vehicle> sorted = store.sorted_items();
    for (const Vehicle &vehicle : sorted) {
        if (matches_mode(vehicle, mode)) {
            result.push_back(vehicle);
        }
    }
    return result;
}

int count_lines(Store &store) {
    set<string> lines;
    vector<Vehicle> vehicles = store.all_items();
    for (const Vehicle &vehicle : vehicles) {
        lines.insert(vehicle.line);
    }
    return static_cast<int>(lines.size());
}
