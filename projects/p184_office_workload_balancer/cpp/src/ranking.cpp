#include "app.hpp"

namespace ranking {

std::vector<RankView> employeeViews(const Store &state) {
    std::vector<RankView> views;
    for (std::size_t index = 0; index < state.emps.size(); index++) {
        const Employee &emp = state.emps[index];
        ll load = store::empLoad(state, emp.id);
        RankView view;
        view.id = emp.id;
        view.name = emp.name;
        view.load = load;
        view.remaining = static_cast<ll>(emp.capacity) - load;
        views.push_back(view);
    }
    return views;
}

bool compareViews(const RankView &left, const RankView &right) {
    if (left.load != right.load) {
        return left.load > right.load;
    }
    if (left.remaining != right.remaining) {
        return left.remaining < right.remaining;
    }
    return left.id < right.id;
}

std::vector<RankView> rankEmployees(const Store &state) {
    std::vector<RankView> views = employeeViews(state);
    std::sort(views.begin(), views.end(), compareViews);
    return views;
}

std::vector<std::string> cmdTop(const Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int limit = 0;
    if (!parser::parseInteger(args[0], 1, 100000, limit)) {
        return {"ERR ARG"};
    }
    std::vector<RankView> ranked = rankEmployees(state);
    std::vector<std::string> rows;
    rows.push_back("TOP " + std::to_string(limit));
    int count = 0;
    for (std::size_t index = 0; index < ranked.size(); index++) {
        if (count >= limit) {
            break;
        }
        count += 1;
        const RankView &view = ranked[index];
        rows.push_back(std::to_string(count) + " " + std::to_string(view.id) + " " +
                       view.name + " " + std::to_string(view.load) + " " +
                       std::to_string(view.remaining));
    }
    rows.push_back("END " + std::to_string(count));
    return rows;
}

}
