#include "app.hpp"

using namespace std;

namespace scm {

Colony::Colony() : planet(""), turn(0), credits(0), alloys(0), energy(30),
    science(0), food(20), pop(4), next_id(1) {
}

Colony::Colony(const string &planet_name, long long start_credits, long long start_alloys)
    : planet(planet_name), turn(0), credits(start_credits), alloys(start_alloys),
      energy(30), science(0), food(20), pop(4), next_id(1) {
}

int Colony::capacity() const {
    int cap = 4;
    for (const Structure &item : structures) {
        if (item.kind == "HAB") {
            cap += item.level * 4;
        }
    }
    return cap;
}

int Colony::total_levels() const {
    int total = 0;
    for (const Structure &item : structures) {
        total += item.level;
    }
    return total;
}

Structure *lookup_structure(Colony &colony, int id) {
    for (Structure &item : colony.structures) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

}
