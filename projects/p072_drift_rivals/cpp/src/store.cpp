#include "app.hpp"

using namespace std;

Car::Car() : cid(0), name(""), grip(1), power(1), damage(0), runs(0),
    best(0) {
}

Car::Car(int id, const string &label, int g, int p) : cid(id), name(label),
    grip(g), power(p), damage(0), runs(0), best(0) {
}

World::World() : inited(false), base(0), segments(0), runs(0), cars() {
}

void World::reset(int b, int s) {
    inited = true;
    base = b;
    segments = s;
    runs = 0;
    cars.clear();
}

Car *World::find(int cid) {
    for (size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return &cars[i];
        }
    }
    return NULL;
}

const Car *World::find(int cid) const {
    for (size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].cid == cid) {
            return &cars[i];
        }
    }
    return NULL;
}

Car *World::add(int cid, const string &name, int grip, int power) {
    Car car(cid, name, grip, power);
    cars.push_back(car);
    return &cars[cars.size() - 1];
}

vector<int> World::ids() const {
    vector<int> out;
    for (size_t i = 0; i < cars.size(); i += 1) {
        out.push_back(cars[i].cid);
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        for (size_t j = i + 1; j < out.size(); j += 1) {
            if (out[j] < out[i]) {
                int tmp = out[i];
                out[i] = out[j];
                out[j] = tmp;
            }
        }
    }
    return out;
}

int World::count() const {
    return static_cast<int>(cars.size());
}

int World::damaged_count() const {
    int total = 0;
    for (size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].damage > 0) {
            total += 1;
        }
    }
    return total;
}
