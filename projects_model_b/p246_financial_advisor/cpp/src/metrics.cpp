#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

i64 engine::met_weighted_yield(const Client &client) {
    if (client.budget == 0) {
        return 0;
    }
    return dom_gain(client) * 10000 / client.budget;
}

ScoreStats engine::met_stats(const vector<const Client *> &clients) {
    ScoreStats stats;
    if (clients.empty()) {
        return stats;
    }
    vector<i64> values;
    values.reserve(clients.size());
    for (const Client *client : clients) {
        values.push_back(dom_score(*client));
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.count = static_cast<int>(values.size());
    stats.mean = total / static_cast<i64>(stats.count);
    stats.median = values[static_cast<size_t>((stats.count - 1) / 2)];
    stats.top = values.back();
    return stats;
}

string engine::met_client_line(const Client &client) {
    return "CLIENT " + client.cid + " " + (client.risk == 0 ? "low" : client.risk == 1 ? "mid" : "high") +
           " " + to_string(client.budget) + " " + to_string(dom_score(client));
}

vector<string> engine::met_report(const Client &client) {
    const i64 invested = dom_invested(client);
    vector<string> lines = {
        "REPORT client=" + client.cid,
        "NAME " + client.name,
        "BUDGET " + to_string(client.budget),
        "INVESTED " + to_string(invested),
        "FREE " + to_string(client.budget - invested),
        "RISK " + (client.risk == 0 ? string("low") : client.risk == 1 ? string("mid") : string("high")),
        "GAIN " + to_string(dom_gain(client)),
        "YIELD_BPS " + to_string(met_weighted_yield(client)),
        "SCORE " + to_string(dom_score(client)),
    };
    for (int index = 0; index < 4; ++index) {
        const i64 amount = client.alloc[static_cast<size_t>(index)];
        if (amount > 0) {
            const Product &product = kProducts[static_cast<size_t>(index)];
            lines.push_back("ALLOC " + string(product.code) + " " + to_string(amount) + " " +
                            to_string(product.bps) + " " + to_string(amount * product.bps / 10000));
        }
    }
    lines.push_back("END");
    return lines;
}

string engine::met_stats_line(const ScoreStats &stats) {
    return "STATS count=" + to_string(stats.count) + " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) + " top=" + to_string(stats.top);
}

const char *engine::met_status_text(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Dup: return "DUP";
        case Status::Product: return "PRODUCT";
        case Status::Policy: return "POLICY";
        case Status::Budget: return "BUDGET";
        case Status::Syntax: return "SYNTAX";
        default: return "OK";
    }
}
