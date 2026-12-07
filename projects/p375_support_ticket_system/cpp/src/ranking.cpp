#include "app.hpp"

namespace app {

int score(const Ticket &item) {
    int bonus = 0;
    if (item.state == "OPEN") {
        bonus = 400;
    } else if (item.state == "PENDING") {
        bonus = 250;
    } else if (item.state == "RESOLVED") {
        bonus = 100;
    }
    return item.priority * 1000 + item.minutes / 20 + item.escalated * 250 + bonus;
}

bool rankLess(const Ticket &left, const Ticket &right) {
    int a = score(left);
    int b = score(right);
    if (a != b) {
        return a > b;
    }
    return left.tid < right.tid;
}

std::vector<Ticket> sortItems(const std::vector<Ticket> &items) {
    std::vector<Ticket> ordered = items;
    std::sort(ordered.begin(), ordered.end(), rankLess);
    return ordered;
}

Outcome runTop(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return makeFail("ERR SYNTAX");
    }
    int k = 0;
    if (!parseK(args[0], k)) {
        return makeFail("ERR K");
    }
    std::vector<Ticket> ordered = sortItems(store.items);
    int limit = k;
    if (limit > (int)ordered.size()) {
        limit = (int)ordered.size();
    }
    Outcome result;
    result.ok = true;
    result.lines.push_back("OK TOP " + std::to_string(limit));
    int index = 0;
    while (index < limit) {
        const Ticket &item = ordered[index];
        result.lines.push_back("R " + std::to_string(index + 1) + " " + item.tid +
                               " " + std::to_string(score(item)));
        index += 1;
    }
    return result;
}

}  // namespace app
