#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace {
struct ModeRow {
    int count;
    int capacity;
    int fares;
};

struct Report {
    int count;
    int capacity;
    int fare_sum;
    int mean;
    int median;
    int lines;
    ModeRow modes[3];
};

ModeRow build_mode_row(Store &store, const string &mode) {
    ModeRow row{0, 0, 0};
    vector<Vehicle> vehicles = store.all_items();
    for (const Vehicle &vehicle : vehicles) {
        if (vehicle.mode != mode) {
            continue;
        }
        row.count += 1;
        row.capacity += vehicle.capacity;
        row.fares += vehicle.fare;
    }
    return row;
}

Report aggregate(Store &store) {
    Report report{};
    vector<Vehicle> vehicles = store.all_items();
    report.count = static_cast<int>(vehicles.size());
    vector<int> fares;
    for (const Vehicle &vehicle : vehicles) {
        report.capacity += vehicle.capacity;
        report.fare_sum += vehicle.fare;
        fares.push_back(vehicle.fare);
    }
    if (report.count > 0) {
        report.mean = report.fare_sum / report.count;
        sort(fares.begin(), fares.end());
        report.median = fares[(report.count - 1) / 2];
    }
    report.lines = count_lines(store);
    for (int index = 0; index < 3; index += 1) {
        report.modes[index] = build_mode_row(store, MODE_NAMES[index]);
    }
    return report;
}
}

string stats_command(Store &store) {
    Report report = aggregate(store);
    ostringstream out;
    out << "COUNT " << report.count;
    out << "\nTOTAL_CAPACITY " << report.capacity;
    out << "\nFARE_SUM " << report.fare_sum;
    out << "\nFARE_MEAN " << report.mean;
    out << "\nFARE_MEDIAN " << report.median;
    out << "\nLINES " << report.lines;
    for (int index = 0; index < 3; index += 1) {
        const ModeRow &row = report.modes[index];
        out << "\nMODE " << MODE_NAMES[index] << " " << row.count
            << " " << row.capacity << " " << row.fares;
    }
    return out.str();
}
