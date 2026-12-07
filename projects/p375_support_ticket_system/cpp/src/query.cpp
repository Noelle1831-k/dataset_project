#include "app.hpp"

namespace app {

std::vector<Ticket> selectItems(const std::vector<Ticket> &items,
                                const std::string &state,
                                const std::string &agent,
                                bool hasAgent) {
    std::vector<Ticket> picked;
    for (size_t i = 0; i < items.size(); i += 1) {
        const Ticket &item = items[i];
        if (state != "ALL" && item.state != state) {
            continue;
        }
        if (hasAgent && item.agent != agent) {
            continue;
        }
        picked.push_back(item);
    }
    return picked;
}

std::string formatDetail(const Ticket &item) {
    std::string line = "T ";
    line += item.tid;
    line += " " + std::to_string(item.priority);
    line += " " + item.state;
    line += " " + item.agent;
    line += " " + std::to_string(item.minutes);
    line += " " + std::to_string(item.escalated);
    line += " " + std::to_string(score(item));
    line += " " + item.subject;
    return line;
}

Outcome runQuery(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 1 || args.size() > 2) {
        return makeFail("ERR SYNTAX");
    }
    const std::string &wanted = args[0];
    if (wanted != "ALL" && !validState(wanted)) {
        return makeFail("ERR STATE");
    }
    bool hasAgent = args.size() == 2;
    std::string agent = hasAgent ? args[1] : "";
    std::vector<Ticket> picked = selectItems(store.items, wanted, agent, hasAgent);
    std::vector<Ticket> ordered = sortItems(picked);
    Outcome result;
    result.ok = true;
    result.lines.push_back("OK QUERY " + std::to_string(ordered.size()));
    for (size_t i = 0; i < ordered.size(); i += 1) {
        result.lines.push_back(formatDetail(ordered[i]));
    }
    return result;
}

}  // namespace app
