#include "app.hpp"

#include <iostream>

std::vector<std::string> handleAdd(Store &store, History &history, const std::vector<std::string> &parts) {
    std::vector<std::string> lines;
    if (parts.size() != 9) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (!validName(parts[1])) {
        lines.push_back("ERR BAD_ID");
        return lines;
    }
    if (!validName(parts[2]) || !validName(parts[3])) {
        lines.push_back("ERR BAD_NAME");
        return lines;
    }
    if (!validMode(parts[4])) {
        lines.push_back("ERR BAD_MODE");
        return lines;
    }
    int distance = 0;
    int duration = 0;
    int cost = 0;
    int traffic = 0;
    if (!parseIntToken(parts[5], 1, 10000, distance) || !parseIntToken(parts[6], 1, 10000, duration) ||
        !parseIntToken(parts[7], 0, 1000000, cost) || !parseIntToken(parts[8], 0, 100, traffic)) {
        lines.push_back("ERR BAD_INT");
        return lines;
    }
    Route route;
    route.id = parts[1];
    route.origin = parts[2];
    route.destination = parts[3];
    route.mode = parts[4];
    route.distance = distance;
    route.duration = duration;
    route.cost = cost;
    route.traffic = traffic;
    std::string status = mutationAdd(store, history, route);
    if (status == "OK") {
        lines.push_back("OK ADD " + parts[1]);
    } else {
        lines.push_back(status);
    }
    return lines;
}

std::vector<std::string> handleUpdate(Store &store, History &history, const std::vector<std::string> &parts) {
    std::vector<std::string> lines;
    if (parts.size() != 5) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int duration = 0;
    int cost = 0;
    int traffic = 0;
    if (!parseIntToken(parts[2], 1, 10000, duration) || !parseIntToken(parts[3], 0, 1000000, cost) ||
        !parseIntToken(parts[4], 0, 100, traffic)) {
        lines.push_back("ERR BAD_INT");
        return lines;
    }
    std::string status = mutationUpdate(store, history, parts[1], duration, cost, traffic);
    if (status == "OK") {
        lines.push_back("OK UPDATE " + parts[1]);
    } else {
        lines.push_back(status);
    }
    return lines;
}

std::vector<std::string> handleDel(Store &store, History &history, const std::vector<std::string> &parts) {
    std::vector<std::string> lines;
    if (parts.size() != 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string status = mutationDelete(store, history, parts[1]);
    if (status == "OK") {
        lines.push_back("OK DEL " + parts[1]);
    } else {
        lines.push_back(status);
    }
    return lines;
}

std::vector<std::string> handleQuery(Store &store, const std::vector<std::string> &parts) {
    std::vector<std::string> lines;
    if (parts.size() != 4) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int maxCost = 0;
    if (!parseIntToken(parts[3], 0, 2000000000, maxCost)) {
        lines.push_back("ERR BAD_INT");
        return lines;
    }
    std::vector<Route> found = querySelect(store, parts[1], parts[2], maxCost);
    lines.push_back("ROUTES " + std::to_string(found.size()));
    for (std::size_t i = 0; i < found.size(); i += 1) {
        lines.push_back(routeRender(found[i]));
    }
    return lines;
}

std::vector<std::string> handleSchedule(Store &store, const std::vector<std::string> &parts) {
    std::vector<std::string> lines;
    if (parts.size() != 5) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int maxCost = 0;
    int limit = 0;
    if (!parseIntToken(parts[3], 0, 2000000000, maxCost) || !parseIntToken(parts[4], 1, 20, limit)) {
        lines.push_back("ERR BAD_INT");
        return lines;
    }
    std::vector<Route> chosen = rankingTop(store, parts[1], parts[2], maxCost, limit);
    lines.push_back("SCHEDULE " + std::to_string(chosen.size()));
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        lines.push_back(rankingOption(static_cast<int>(i + 1), chosen[i]));
    }
    return lines;
}

std::vector<std::string> processLine(Store &store, History &history, const std::string &line) {
    std::vector<std::string> parts = tokenize(line);
    std::vector<std::string> lines;
    if (parts.empty()) {
        return lines;
    }
    if (parts[0] == "ADD") {
        return handleAdd(store, history, parts);
    }
    if (parts[0] == "UPDATE") {
        return handleUpdate(store, history, parts);
    }
    if (parts[0] == "DEL") {
        return handleDel(store, history, parts);
    }
    if (parts[0] == "QUERY") {
        return handleQuery(store, parts);
    }
    if (parts[0] == "SCHEDULE") {
        return handleSchedule(store, parts);
    }
    if (parts[0] == "UNDO") {
        if (parts.size() != 1) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        lines.push_back(historyUndo(history, store));
        return lines;
    }
    if (parts[0] == "STATS") {
        if (parts.size() != 2) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        if (parts[1] != "ALL" && !validMode(parts[1])) {
            lines.push_back("ERR BAD_MODE");
            return lines;
        }
        return statsLines(store, parts[1]);
    }
    lines.push_back("ERR UNKNOWN_CMD");
    return lines;
}

int main(void) {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = processLine(store, history, line);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << '\n';
        }
    }
    return 0;
}
