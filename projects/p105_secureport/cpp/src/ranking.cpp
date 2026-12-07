#include "app.hpp"

namespace ranking {

vector<Port> ranked(const Registry &reg) {
    vector<Port> items = store::allPorts(reg);
    std::sort(items.begin(), items.end(), [](const Port &left, const Port &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.denied != right.denied) {
            return left.denied > right.denied;
        }
        if (left.port != right.port) {
            return left.port < right.port;
        }
        return left.id < right.id;
    });
    return items;
}

string formatRank(size_t position, const Port &item) {
    return std::to_string(position) + " " + item.id + " " +
           std::to_string(item.port) + " " + item.proto + " " + item.action + " " +
           std::to_string(item.score) + " " + std::to_string(item.denied);
}

vector<string> topPorts(const Registry &reg, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parser::parseInt(args[0], limit)) {
        return {"ERR INT"};
    }
    if (limit < 0 || limit > limits::MAX_TOP) {
        return {"ERR RANGE"};
    }
    vector<Port> items = ranked(reg);
    size_t take = static_cast<size_t>(limit);
    if (take > items.size()) {
        take = items.size();
    }
    vector<string> rows;
    rows.push_back("TOP " + std::to_string(take));
    for (size_t index = 0; index < take; index += 1) {
        rows.push_back(formatRank(index + 1, items[index]));
    }
    return rows;
}

}  // namespace ranking
