#include "app.hpp"

#include <cstdio>
#include <string>
#include <vector>

namespace mon {

static std::vector<std::string> rejectWith(const std::string &code) {
    std::vector<std::string> lines;
    lines.push_back(code);
    return lines;
}

std::vector<std::string> showFlow(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return rejectWith("ERR ARGS");
    }
    long long idValue = 0;
    if (!parseBounded(tokens, 1, 1, MAX_ID, idValue)) {
        std::string code = classifyError(tokens, 1, 1, MAX_ID);
        if (code.empty()) {
            code = "ERR RANGE";
        }
        return rejectWith(code);
    }
    const Flow *flow = storeGetConst(store, static_cast<int>(idValue));
    if (flow == nullptr) {
        return rejectWith("ERR NOENT");
    }
    int score = riskScore(*flow);
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "FLOW %d %s %s %d %lld %d %d %s", flow->id, flow->src.c_str(),
                  flow->dst.c_str(), flow->port, flow->bytes, flow->flags, score, riskBand(score).c_str());
    return std::vector<std::string>(1, std::string(buffer));
}

std::vector<std::string> filterFlows(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return rejectWith("ERR ARGS");
    }
    long long port = -1;
    if (tokens[1] != "ALL") {
        if (!parseBounded(tokens, 1, 1, MAX_PORT, port)) {
            std::string code = classifyError(tokens, 1, 1, MAX_PORT);
            if (code.empty()) {
                code = "ERR RANGE";
            }
            return rejectWith(code);
        }
    }
    long long minBytes = 0;
    if (!parseBounded(tokens, 2, 0, MAX_BYTES, minBytes)) {
        std::string code = classifyError(tokens, 2, 0, MAX_BYTES);
        if (code.empty()) {
            code = "ERR RANGE";
        }
        return rejectWith(code);
    }
    std::vector<const Flow *> matches;
    std::vector<int> ids = storeIds(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        const Flow *flow = storeGetConst(store, ids[i]);
        if (flow == nullptr) {
            continue;
        }
        if (flow->bytes < minBytes) {
            continue;
        }
        if (port >= 0 && static_cast<long long>(flow->port) != port) {
            continue;
        }
        matches.push_back(flow);
    }
    std::vector<std::string> lines;
    char header[64];
    std::snprintf(header, sizeof(header), "Q %d", static_cast<int>(matches.size()));
    lines.push_back(std::string(header));
    for (size_t i = 0; i < matches.size(); ++i) {
        const Flow *flow = matches[i];
        char row[256];
        std::snprintf(row, sizeof(row), "ROW %d %s %d %lld %d", flow->id, flow->src.c_str(), flow->port, flow->bytes,
                      riskScore(*flow));
        lines.push_back(std::string(row));
    }
    return lines;
}

}  // namespace mon
