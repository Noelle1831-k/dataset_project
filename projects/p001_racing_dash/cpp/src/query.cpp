#include "app.hpp"

std::string cmdState(World &world, const std::vector<std::string> &args) {
    needArgs(args, 1);
    Race &race = requireRace(world);
    Car *car = findCar(race, args[0]);
    std::string out = "STATE " + car->id + " " + car->status;
    out += " " + std::to_string(car->pos);
    out += " " + std::to_string(car->lane);
    out += " " + std::to_string(car->ticks);
    out += " " + std::to_string(car->traffic_hits);
    out += " " + std::to_string(car->nos);
    return out;
}

std::string cmdStandings(World &world, const std::vector<std::string> &args) {
    needArgs(args, 0);
    Race &race = requireRace(world);
    std::vector<Car *> cars = allCars(race);
    std::vector<std::pair<int, Car *> > rows = rankRows(cars);
    std::string out = "STANDINGS " + std::to_string(rows.size());
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        int rank = rows[i].first;
        Car *car = rows[i].second;
        out += "\nROW " + std::to_string(rank);
        out += " " + car->id + " " + car->status;
        out += " " + std::to_string(car->pos);
        out += " " + std::to_string(car->ticks);
    }
    return out;
}
