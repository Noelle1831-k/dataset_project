#include "app.hpp"

#include <string>
#include <vector>

namespace mon {

static MutationResult rejection(const std::string &code) {
    MutationResult result;
    result.error = code;
    result.id = 0;
    result.score = 0;
    return result;
}

static MutationResult fieldRejection(const std::vector<std::string> &tokens, size_t index, long long low, long long high) {
    std::string code = classifyError(tokens, index, low, high);
    if (code.empty()) {
        code = "ERR RANGE";
    }
    return rejection(code);
}

MutationResult addFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return rejection("ERR ARGS");
    }
    long long idValue = 0;
    if (!parseBounded(tokens, 1, 1, MAX_ID, idValue)) {
        return fieldRejection(tokens, 1, 1, MAX_ID);
    }
    if (!isName(tokens[2])) {
        return rejection("ERR NAME");
    }
    if (!isName(tokens[3])) {
        return rejection("ERR NAME");
    }
    long long portValue = 0;
    if (!parseBounded(tokens, 4, 1, MAX_PORT, portValue)) {
        return fieldRejection(tokens, 4, 1, MAX_PORT);
    }
    long long byteValue = 0;
    if (!parseBounded(tokens, 5, 0, MAX_BYTES, byteValue)) {
        return fieldRejection(tokens, 5, 0, MAX_BYTES);
    }
    long long flagValue = 0;
    if (!parseBounded(tokens, 6, 0, MAX_FLAGS, flagValue)) {
        return fieldRejection(tokens, 6, 0, MAX_FLAGS);
    }
    int id = static_cast<int>(idValue);
    if (storeHas(store, id)) {
        return rejection("ERR DUP");
    }
    Flow flow = makeFlow(id, tokens[2], tokens[3], static_cast<int>(portValue), byteValue, static_cast<int>(flagValue));
    storeInsert(store, flow);
    journalAdd(journal, flow);
    MutationResult ok;
    ok.error = "";
    ok.id = id;
    ok.score = riskScore(flow);
    return ok;
}

MutationResult updateFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return rejection("ERR ARGS");
    }
    long long idValue = 0;
    if (!parseBounded(tokens, 1, 1, MAX_ID, idValue)) {
        return fieldRejection(tokens, 1, 1, MAX_ID);
    }
    int id = static_cast<int>(idValue);
    Flow *flow = storeGet(store, id);
    if (flow == nullptr) {
        return rejection("ERR NOENT");
    }
    long long byteValue = 0;
    if (!parseBounded(tokens, 2, 0, MAX_BYTES, byteValue)) {
        return fieldRejection(tokens, 2, 0, MAX_BYTES);
    }
    long long flagValue = 0;
    if (!parseBounded(tokens, 3, 0, MAX_FLAGS, flagValue)) {
        return fieldRejection(tokens, 3, 0, MAX_FLAGS);
    }
    journalUpdate(journal, id, flow->bytes, flow->flags);
    flow->bytes = byteValue;
    flow->flags = static_cast<int>(flagValue);
    MutationResult ok;
    ok.error = "";
    ok.id = id;
    ok.score = riskScore(*flow);
    return ok;
}

MutationResult deleteFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return rejection("ERR ARGS");
    }
    long long idValue = 0;
    if (!parseBounded(tokens, 1, 1, MAX_ID, idValue)) {
        return fieldRejection(tokens, 1, 1, MAX_ID);
    }
    int id = static_cast<int>(idValue);
    Flow *flow = storeGet(store, id);
    if (flow == nullptr) {
        return rejection("ERR NOENT");
    }
    journalDelete(journal, *flow);
    storeRemove(store, id);
    MutationResult ok;
    ok.error = "";
    ok.id = id;
    ok.score = 0;
    return ok;
}

}  // namespace mon
