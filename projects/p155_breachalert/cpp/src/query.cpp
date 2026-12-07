#include "app.hpp"

#include <algorithm>

static std::string rowText(const Item &item) {
    return "ROW " + std::to_string(item.iid) + " " + std::to_string(item.sev) +
           " " + std::to_string(item.risk) + " " + item.asset + " " + item.state;
}

std::vector<std::string> cmdQuery(const Store &store, const std::string &state,
                                  int minRisk) {
    std::vector<Item> rows;
    for (const Item &item : store.items) {
        if (state != "*" && item.state != state) {
            continue;
        }
        if (item.risk < minRisk) {
            continue;
        }
        rows.push_back(item);
    }
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(static_cast<int>(rows.size())));
    for (const Item &item : rows) {
        lines.push_back(rowText(item));
    }
    return lines;
}

std::vector<std::string> cmdScan(const Store &store, const std::string &prefix,
                                 int minRisk) {
    std::vector<Item> rows;
    for (const Item &item : store.items) {
        if (item.asset.rfind(prefix, 0) != 0) {
            continue;
        }
        if (item.risk < minRisk) {
            continue;
        }
        rows.push_back(item);
    }
    std::sort(rows.begin(), rows.end(), [](const Item &a, const Item &b) {
        if (a.risk != b.risk) {
            return a.risk > b.risk;
        }
        return a.iid < b.iid;
    });
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(static_cast<int>(rows.size())));
    for (const Item &item : rows) {
        lines.push_back(rowText(item));
    }
    return lines;
}

std::vector<std::string> cmdAlerts(const Store &store) {
    std::vector<Item> rows;
    for (const Item &item : store.items) {
        if (item.state == "OPEN" && item.risk >= ALERT_RISK) {
            rows.push_back(item);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Item &a, const Item &b) {
        if (a.risk != b.risk) {
            return a.risk > b.risk;
        }
        return a.iid < b.iid;
    });
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(static_cast<int>(rows.size())));
    for (const Item &item : rows) {
        lines.push_back("ALERT " + std::to_string(item.iid) + " " +
                        std::to_string(item.risk) + " " + item.asset);
    }
    return lines;
}
