#include "app.hpp"

vector<string> get_route(Store &st, const string &rid) {
    Leg &leg = store_need(st, rid);
    vector<string> lines;
    lines.push_back("ROUTE " + leg.id + " " + leg.name + " " + leg.mode + " " +
                    std::to_string(leg.start) + " " + std::to_string(leg.end) +
                    " " + std::to_string(duration_of(leg)) + " " +
                    std::to_string(leg.dist) + " " + std::to_string(leg.cost) +
                    " " + std::to_string(value_of(leg)));
    return lines;
}

vector<string> list_routes(Store &st, const string &mode, bool filter_mode,
                           int max_cost, bool filter_cost) {
    vector<string> ids = store_ids(st);
    vector<string> rows;
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Leg &leg = st.routes[ids[i]];
        if (filter_mode && leg.mode != mode) {
            continue;
        }
        if (filter_cost && leg.cost > max_cost) {
            continue;
        }
        string row = "ITEM " + leg.id + " " + leg.name + " " + leg.mode + " " +
                     std::to_string(leg.start) + " " + std::to_string(leg.end) +
                     " " + std::to_string(leg.dist) + " " +
                     std::to_string(leg.cost) + " " + std::to_string(value_of(leg));
        rows.push_back(row);
    }
    vector<string> lines;
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i]);
    }
    lines.push_back("END");
    return lines;
}
