#include "app.hpp"

#include <algorithm>

namespace {

bool finishedLess(Car *left, Car *right) {
    if (left->ticks != right->ticks) {
        return left->ticks < right->ticks;
    }
    return left->id < right->id;
}

bool positionLess(Car *left, Car *right) {
    if (left->pos != right->pos) {
        return left->pos > right->pos;
    }
    return left->id < right->id;
}

}  // namespace

std::vector<Car *> orderCars(const std::vector<Car *> &cars) {
    std::vector<Car *> finished;
    std::vector<Car *> running;
    std::vector<Car *> crashed;
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        Car *car = cars[i];
        if (car->status == "FINISHED") {
            finished.push_back(car);
        } else if (car->status == "RUNNING") {
            running.push_back(car);
        } else {
            crashed.push_back(car);
        }
    }
    std::sort(finished.begin(), finished.end(), finishedLess);
    std::sort(running.begin(), running.end(), positionLess);
    std::sort(crashed.begin(), crashed.end(), positionLess);
    std::vector<Car *> ordered;
    ordered.insert(ordered.end(), finished.begin(), finished.end());
    ordered.insert(ordered.end(), running.begin(), running.end());
    ordered.insert(ordered.end(), crashed.begin(), crashed.end());
    return ordered;
}

std::vector<std::pair<int, Car *> > rankRows(const std::vector<Car *> &cars) {
    std::vector<Car *> ordered = orderCars(cars);
    std::vector<std::pair<int, Car *> > rows;
    int rank = 1;
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        rows.push_back(std::make_pair(rank, ordered[i]));
        rank += 1;
    }
    return rows;
}

Car *leader(const std::vector<Car *> &cars) {
    std::vector<Car *> ordered = orderCars(cars);
    if (ordered.empty()) {
        return nullptr;
    }
    return ordered[0];
}
