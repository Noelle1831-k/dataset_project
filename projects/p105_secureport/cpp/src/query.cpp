#include "app.hpp"

namespace query {

vector<Port> ordered(const Registry &reg) {
    vector<Port> items = store::allPorts(reg);
    std::sort(items.begin(), items.end(), [](const Port &left, const Port &right) {
        if (left.port != right.port) {
            return left.port < right.port;
        }
        return left.id < right.id;
    });
    return items;
}

bool matches(const Port &item, const string &action) {
    if (action == "ALL") {
        return true;
    }
    return item.action == action;
}

string formatRecord(const Port &item) {
    return item.id + " " + std::to_string(item.port) + " " + item.proto + " " +
           item.action + " " + std::to_string(item.score) + " " +
           std::to_string(item.hits) + " " + std::to_string(item.denied);
}

vector<string> listPorts(const Registry &reg, const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR ARG"};
    }
    string action = "ALL";
    if (args.size() == 1) {
        action = args[0];
    }
    if (action != "ALL" && !parser::validAction(action)) {
        return {"ERR ACTION"};
    }
    vector<string> rows;
    vector<Port> items = ordered(reg);
    for (size_t index = 0; index < items.size(); index += 1) {
        if (matches(items[index], action)) {
            rows.push_back(formatRecord(items[index]));
        }
    }
    vector<string> output;
    output.push_back("LIST " + std::to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); index += 1) {
        output.push_back(rows[index]);
    }
    return output;
}

vector<string> rangeScan(const Registry &reg, const vector<string> &args) {
    if (args.size() < 2 || args.size() > 3) {
        return {"ERR ARG"};
    }
    long long low = 0;
    long long high = 0;
    if (!parser::parseInt(args[0], low) || !parser::parseInt(args[1], high)) {
        return {"ERR INT"};
    }
    if (low < limits::PORT_MIN || high > limits::PORT_MAX || low > high) {
        return {"ERR RANGE"};
    }
    string action = "ALL";
    if (args.size() == 3) {
        action = args[2];
        if (!parser::validAction(action)) {
            return {"ERR ACTION"};
        }
    }
    vector<string> rows;
    vector<Port> items = ordered(reg);
    for (size_t index = 0; index < items.size(); index += 1) {
        const Port &item = items[index];
        if (item.port < low || item.port > high) {
            continue;
        }
        if (matches(item, action)) {
            rows.push_back(formatRecord(item));
        }
    }
    vector<string> output;
    output.push_back("SCAN " + std::to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); index += 1) {
        output.push_back(rows[index]);
    }
    return output;
}

}  // namespace query
