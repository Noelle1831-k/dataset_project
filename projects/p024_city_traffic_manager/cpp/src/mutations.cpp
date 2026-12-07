#include "app.hpp"

std::vector<std::string> cmdInit(City &city, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    ll budget = 0;
    if (!parseRange(tokens[1], 0, 1000000000LL, budget)) {
        return {"ERR ARG"};
    }
    if (city.initialized) {
        return {"ERR STATE"};
    }
    city.initialized = true;
    city.budget = budget;
    return {"OK " + std::to_string(budget)};
}

std::vector<std::string> cmdAdd(City &city, const std::vector<std::string> &tokens,
                                Recorder &rec) {
    if (tokens.size() != 7) {
        return {"ERR ARG"};
    }
    if (!isName(tokens[1]) || !isName(tokens[2])) {
        return {"ERR ARG"};
    }
    if (!isName(tokens[3]) || tokens[2] == tokens[3]) {
        return {"ERR ARG"};
    }
    ll cap = 0;
    ll demand = 0;
    ll cost = 0;
    if (!parseRange(tokens[4], 1, 100000, cap)) {
        return {"ERR ARG"};
    }
    if (!parseRange(tokens[5], 0, 100000, demand)) {
        return {"ERR ARG"};
    }
    if (!parseRange(tokens[6], 0, 1000000000LL, cost)) {
        return {"ERR ARG"};
    }
    if (roadIndex(city, tokens[1]) >= 0) {
        return {"ERR DUP"};
    }
    if (cost > city.budget) {
        return {"ERR BUDGET"};
    }
    Road road;
    road.id = tokens[1];
    road.src = tokens[2];
    road.dst = tokens[3];
    road.cap = cap;
    road.demand = demand;
    road.cost = cost;
    city.roads.push_back(road);
    city.budget -= cost;
    recordAdd(rec, road.id, cost);
    return {"OK " + road.id + " " + std::to_string(city.budget)};
}

std::vector<std::string> cmdDrop(City &city, const std::vector<std::string> &tokens,
                                 Recorder &rec) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    if (!isName(tokens[1])) {
        return {"ERR ARG"};
    }
    ll index = roadIndex(city, tokens[1]);
    if (index < 0) {
        return {"ERR NOENT"};
    }
    Road road = city.roads[static_cast<std::size_t>(index)];
    ll refund = floorDiv(road.cost, 2);
    city.roads.erase(city.roads.begin() + index);
    city.budget += refund;
    recordDrop(rec, road, index, refund);
    return {"OK " + road.id + " " + std::to_string(refund) + " " +
            std::to_string(city.budget)};
}

std::vector<std::string> cmdSignal(City &city, const std::vector<std::string> &tokens,
                                   Recorder &rec) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    if (!isName(tokens[1])) {
        return {"ERR ARG"};
    }
    ll green = 0;
    ll cycle = 0;
    if (!parseRange(tokens[2], 1, 100000, green)) {
        return {"ERR ARG"};
    }
    if (!parseRange(tokens[3], 1, 100000, cycle)) {
        return {"ERR ARG"};
    }
    if (green > cycle) {
        return {"ERR ARG"};
    }
    Signal *previous = findSignal(city, tokens[1]);
    recordSignal(rec, tokens[1], previous);
    if (previous == nullptr) {
        Signal entry;
        entry.node = tokens[1];
        entry.green = green;
        entry.cycle = cycle;
        city.signals.push_back(entry);
    } else {
        previous->green = green;
        previous->cycle = cycle;
    }
    return {"OK " + tokens[1] + " " + std::to_string(green) + " " +
            std::to_string(cycle)};
}

std::vector<std::string> cmdStep(City &city, const std::vector<std::string> &tokens,
                                 Recorder &rec) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    ll ticks = 0;
    if (!parseInt(tokens[1], ticks)) {
        return {"ERR ARG"};
    }
    if (ticks < 1 || ticks > 1000) {
        return {"ERR RANGE"};
    }
    ll before = city.moved;
    StepSnap snap = snapshotStep(city);
    for (ll round = 0; round < ticks; round += 1) {
        city.tick += 1;
        for (std::size_t index = 0; index < city.roads.size(); index += 1) {
            Road &road = city.roads[index];
            Signal *signal = findSignal(city, road.src);
            bool opened = true;
            if (signal != nullptr) {
                opened = (city.tick % signal->cycle) < signal->green;
            }
            ll avail = road.queue + road.demand;
            ll flow = opened ? std::min(road.cap, avail) : 0;
            road.queue = avail - flow;
            road.flow = flow;
            road.moved += flow;
            city.arrived += road.demand;
            city.moved += flow;
            city.delay += road.queue;
        }
        recordPeak(city);
    }
    recordStep(rec, snap);
    return {"STEP " + std::to_string(city.tick) + " " +
            std::to_string(city.moved - before) + " " +
            std::to_string(totalQueued(city))};
}
