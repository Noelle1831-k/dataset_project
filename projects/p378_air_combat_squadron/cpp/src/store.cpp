#include "app.hpp"

using namespace std;

Plane::Plane()
    : pid(""), cls(""), atk(0), defense(0), speed(0), cost(0), missions(0), kills(0), damage(0) {
}

Plane::Plane(const string &id, const string &kind, int a, int d, int s, int c)
    : pid(id), cls(kind), atk(a), defense(d), speed(s), cost(c), missions(0), kills(0), damage(0) {
}

int Plane::power() const {
    return atk * 3 + defense * 2 + speed;
}

int Plane::field_value(const string &name) const {
    if (name == "atk") {
        return atk;
    }
    if (name == "def") {
        return defense;
    }
    if (name == "speed") {
        return speed;
    }
    if (name == "power") {
        return power();
    }
    if (name == "missions") {
        return missions;
    }
    if (name == "kills") {
        return kills;
    }
    return damage;
}

void Plane::set_field(const string &name, int value) {
    if (name == "atk") {
        atk = value;
    } else if (name == "def") {
        defense = value;
    } else {
        speed = value;
    }
}

Snapshot::Snapshot() : name(""), credits(0), fuel(0), turn(0) {
}

Squadron::Squadron() {
    reset("none", 0, 0);
}

void Squadron::reset(const string &fresh_name, int fresh_credits, int fresh_fuel) {
    name = fresh_name;
    credits = fresh_credits;
    fuel = fresh_fuel;
    turn = 0;
    active = true;
    planes.clear();
}

Plane *Squadron::find(const string &pid) {
    for (size_t i = 0; i < planes.size(); i += 1) {
        if (planes[i].pid == pid) {
            return &planes[i];
        }
    }
    return nullptr;
}

void Squadron::insert(const Plane &plane) {
    planes.push_back(plane);
}

int Squadron::count() const {
    return static_cast<int>(planes.size());
}

int Squadron::total_power() const {
    int total = 0;
    for (size_t i = 0; i < planes.size(); i += 1) {
        total += planes[i].power();
    }
    return total;
}

vector<string> Squadron::sorted_ids() const {
    vector<string> ids;
    for (size_t i = 0; i < planes.size(); i += 1) {
        ids.push_back(planes[i].pid);
    }
    for (size_t i = 1; i < ids.size(); i += 1) {
        string key = ids[i];
        size_t j = i;
        while (j > 0 && ids[j - 1] > key) {
            ids[j] = ids[j - 1];
            j -= 1;
        }
        ids[j] = key;
    }
    return ids;
}

Snapshot Squadron::snapshot() const {
    Snapshot snap;
    snap.name = name;
    snap.credits = credits;
    snap.fuel = fuel;
    snap.turn = turn;
    snap.planes = planes;
    return snap;
}

void Squadron::restore(const Snapshot &snap) {
    name = snap.name;
    credits = snap.credits;
    fuel = snap.fuel;
    turn = snap.turn;
    active = true;
    planes = snap.planes;
}
