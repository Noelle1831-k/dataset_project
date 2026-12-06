#include "app.hpp"

#include <algorithm>

std::vector<Structure> ordered_structures(const State &state) {
    std::vector<Structure> items = state.structures;
    std::sort(items.begin(), items.end(),
              [](const Structure &left, const Structure &right) {
                  return left.id < right.id;
              });
    return items;
}

std::vector<Structure> list_by_type(const State &state, int type_id) {
    std::vector<Structure> filtered;
    std::vector<Structure> items = ordered_structures(state);
    for (std::size_t index = 0; index < items.size(); index += 1) {
        if (items[index].type == type_id) {
            filtered.push_back(items[index]);
        }
    }
    return filtered;
}

Structure *lookup_structure(State &state, int structure_id) {
    return find_structure(state, structure_id);
}

std::string format_structure(const Structure &item) {
    return "S id=" + std::to_string(item.id) + " type=" + type_name(item.type)
        + " level=" + std::to_string(item.level)
        + " score=" + std::to_string(structure_score(item));
}

std::vector<std::string> list_lines(const State &state, int type_filter) {
    std::vector<Structure> items;
    if (type_filter >= 0) {
        items = list_by_type(state, type_filter);
    } else {
        items = ordered_structures(state);
    }
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        lines.push_back(format_structure(items[index]));
    }
    lines.push_back("END count=" + std::to_string(static_cast<int>(items.size())));
    return lines;
}

std::vector<std::string> top_lines(const State &state, int limit) {
    std::vector<Structure> items = rank_structures(state);
    std::vector<std::string> lines;
    int count = static_cast<int>(items.size());
    if (limit < count) {
        count = limit;
    }
    for (int position = 1; position <= count; position += 1) {
        const Structure &item = items[static_cast<std::size_t>(position - 1)];
        lines.push_back("R rank=" + std::to_string(position)
                        + " id=" + std::to_string(item.id)
                        + " type=" + type_name(item.type)
                        + " level=" + std::to_string(item.level)
                        + " score=" + std::to_string(structure_score(item)));
    }
    lines.push_back("END count=" + std::to_string(count));
    return lines;
}

std::string state_line(const State &state) {
    return "STATE planet=" + state.planet + " tick=" + std::to_string(state.tick)
        + " pop=" + std::to_string(state.pop)
        + " cap=" + std::to_string(total_capacity(state))
        + " metal=" + std::to_string(state.metal)
        + " energy=" + std::to_string(state.energy)
        + " food=" + std::to_string(state.food)
        + " science=" + std::to_string(state.science)
        + " alerts=" + std::to_string(state.alerts);
}

std::string stats_line(const State &state) {
    Stats summary = compute_stats(state);
    return "STATS structures=" + std::to_string(summary.count)
        + " levels=" + std::to_string(summary.levels)
        + " cap=" + std::to_string(summary.capacity)
        + " mean=" + std::to_string(summary.mean)
        + " median=" + std::to_string(summary.median)
        + " top=" + summary.dominant
        + " score=" + std::to_string(summary.score)
        + " alerts=" + std::to_string(state.alerts);
}
