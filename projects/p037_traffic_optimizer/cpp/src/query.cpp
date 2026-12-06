#include "app.hpp"

std::string cmd_list(Store &store, const std::vector<std::string> &args) {
    if (!argument_count(args, 2)) {
        return "ERR ARGS";
    }
    std::vector<long long> values;
    if (!parse_ints(args, values)) {
        return "ERR ARGS";
    }
    if (!in_range(values[0], 1, MAX_NODE)) {
        return "ERR RANGE";
    }
    if (!in_range(values[1], 0, 10)) {
        return "ERR RANGE";
    }
    int node = static_cast<int>(values[0]);
    int max_congestion = static_cast<int>(values[1]);
    std::vector<int> matches;
    for (int index : store.outgoing(node)) {
        if (store.roads[index].congestion <= max_congestion) {
            matches.push_back(index);
        }
    }
    std::sort(matches.begin(), matches.end(), [&store](int left, int right) {
        const Road &a = store.roads[left];
        const Road &b = store.roads[right];
        if (a.congestion != b.congestion) {
            return a.congestion < b.congestion;
        }
        if (a.accidents != b.accidents) {
            return a.accidents < b.accidents;
        }
        if (a.distance != b.distance) {
            return a.distance < b.distance;
        }
        return a.road_id < b.road_id;
    });
    std::ostringstream output;
    output << "LIST " << matches.size();
    for (int index : matches) {
        const Road &road = store.roads[index];
        output << "\nROAD " << road.road_id << " " << road.dst << " " << road.distance
               << " " << road.speed << " " << road.congestion << " " << road.accidents;
    }
    return output.str();
}
