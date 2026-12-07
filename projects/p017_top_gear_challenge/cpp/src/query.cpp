#include "app.hpp"

std::string status_label(const Car &car) {
    if (car.finished) {
        return "FIN";
    }
    return "RUN";
}

std::string cmd_status(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    const std::string &cid = args[0];
    if (!parse_id(cid)) {
        return "ERR BAD_ID";
    }
    Car *car = find_car(state, cid);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    std::string status = status_label(*car);
    return "STATUS " + cid + " " + std::to_string(car->speed) + " " +
           std::to_string(car->eff) + " " + std::to_string(car->pos) + " " +
           std::to_string(car->fuel) + " " + std::to_string(car->elapsed) + " " +
           std::to_string(car->points) + " " + status;
}
