#include "app.hpp"

#include <algorithm>

bool comesFirst(const Car &left, const Car &right) {
    if (left.best != right.best) {
        return left.best > right.best;
    }
    return left.id < right.id;
}

std::vector<Car> rankedCars(const Store &store) {
    std::vector<Car> result;
    std::vector<Car> cars = orderedCars(store);
    for (std::size_t i = 0; i < cars.size(); ++i) {
        int pos = static_cast<int>(result.size());
        while (pos > 0 && comesFirst(cars[i], result[static_cast<std::size_t>(pos - 1)])) {
            pos -= 1;
        }
        result.insert(result.begin() + static_cast<long>(pos), cars[i]);
    }
    return result;
}

std::vector<std::string> topLines(const Store &store, int limit) {
    std::vector<std::string> lines;
    std::vector<Car> ranked = rankedCars(store);
    for (int index = 0; index < static_cast<int>(ranked.size()); ++index) {
        if (index >= limit) {
            break;
        }
        const Car &car = ranked[static_cast<std::size_t>(index)];
        lines.push_back("TOP rank=" + std::to_string(index + 1) + " id=" + car.id +
                        " best=" + std::to_string(car.best) + " runs=" + std::to_string(car.runs));
    }
    return lines;
}
