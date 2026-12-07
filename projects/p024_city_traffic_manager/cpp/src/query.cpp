#include "app.hpp"

std::string roadView(const Road &road) {
    std::string line = "ROAD " + road.id + " " + road.src + " " + road.dst;
    line += " " + std::to_string(road.cap) + " " + std::to_string(road.demand);
    line += " " + std::to_string(road.cost) + " " + std::to_string(road.queue);
    line += " " + std::to_string(road.flow) + " " + std::to_string(road.moved);
    return line;
}

std::vector<const Road *> matching(const City &city, const std::string *node,
                                   ll minQueue) {
    std::vector<const Road *> picked;
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        const Road &road = city.roads[index];
        bool keep = true;
        if (node != nullptr && road.src != *node) {
            keep = false;
        }
        if (road.queue < minQueue) {
            keep = false;
        }
        if (keep) {
            picked.push_back(&road);
        }
    }
    return picked;
}

ll congestionBp(const Road &road) {
    return floorDiv(road.queue * 10000, road.cap);
}

std::vector<std::string> cmdQuery(City &city, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    if (!isName(tokens[1])) {
        return {"ERR ARG"};
    }
    Road *road = findRoad(city, tokens[1]);
    if (road == nullptr) {
        return {"ERR NOENT"};
    }
    return {roadView(*road)};
}
