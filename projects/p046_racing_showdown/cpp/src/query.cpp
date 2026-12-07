#include "app.hpp"

using namespace std;

static string car_line(const Car &car) {
    return car.cid + " " + car.klass + " p=" + to_string(car.power) + " g=" +
           to_string(car.grip) + " w=" + to_string(car.weight) + " lvl=" +
           to_string(car.level) + " slots=" + to_string(car.slots);
}

string cmd_list(Garage &garage, const vector<string> &args) {
    if (args.size() > 1) {
        return "ERR BAD_ARG";
    }
    string wanted = "";
    if (args.size() == 1) {
        if (!valid_class(args[0])) {
            return "ERR BAD_CLASS";
        }
        wanted = args[0];
    }
    vector<string> lines;
    vector<string> ids = garage_sorted_ids(garage);
    for (size_t i = 0; i < ids.size(); ++i) {
        Car *car = garage_get(garage, ids[i]);
        if (car == nullptr) {
            continue;
        }
        if (!wanted.empty() && car->klass != wanted) {
            continue;
        }
        lines.push_back(car_line(*car));
    }
    lines.push_back("END LIST " + to_string(lines.size()));
    string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            out += "\n";
        }
        out += lines[i];
    }
    return out;
}
