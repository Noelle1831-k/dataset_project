#include "app.hpp"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace mon {

static bool compareFlows(const Flow &left, const Flow &right) {
    int leftScore = riskScore(left);
    int rightScore = riskScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.bytes != right.bytes) {
        return left.bytes > right.bytes;
    }
    return left.id < right.id;
}

std::vector<std::string> topFlows(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    long long limit = 0;
    if (!parseBounded(tokens, 1, 1, MAX_COUNT, limit)) {
        std::vector<std::string> bad;
        std::string code = classifyError(tokens, 1, 1, MAX_COUNT);
        if (code.empty()) {
            code = "ERR RANGE";
        }
        bad.push_back(code);
        return bad;
    }
    std::vector<Flow> flows = storeAll(store);
    std::sort(flows.begin(), flows.end(), compareFlows);
    if (limit < static_cast<long long>(flows.size())) {
        flows.resize(static_cast<size_t>(limit));
    }
    std::vector<std::string> lines;
    char header[64];
    std::snprintf(header, sizeof(header), "TOP %d", static_cast<int>(flows.size()));
    lines.push_back(std::string(header));
    int rank = 0;
    for (size_t i = 0; i < flows.size(); ++i) {
        rank += 1;
        char row[256];
        std::snprintf(row, sizeof(row), "RANK %d %d %d %lld", rank, flows[i].id, riskScore(flows[i]), flows[i].bytes);
        lines.push_back(std::string(row));
    }
    return lines;
}

}  // namespace mon
