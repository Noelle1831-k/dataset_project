#include "app.hpp"

// Driver inspection command.

namespace query {

std::string doQuery(const Garage &garage, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    std::string did;
    if (!parser::parseId(tokens[1], 16, did)) {
        return "ERR BAD_ID";
    }
    const Driver *drv = NULL;
    for (std::size_t i = 0; i < garage.drivers.size(); i += 1) {
        if (garage.drivers[i].id == did) {
            drv = &garage.drivers[i];
            break;
        }
    }
    if (drv == NULL) {
        return "ERR NOT_FOUND";
    }
    return "DRIVER " + drv->id + " " + drv->vehicle + " " +
           std::to_string(drv->skill) + " " + std::to_string(drv->consistency) +
           " " + std::to_string(drv->boost) + " " + std::to_string(drv->runs) +
           " " + std::to_string(drv->best_total) + " " +
           std::to_string(drv->best_lap) + " " + std::to_string(drv->clean_laps);
}

}
