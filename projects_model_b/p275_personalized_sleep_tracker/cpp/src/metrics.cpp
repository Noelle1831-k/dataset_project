#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
i64 percentile(const vector<int> &values, int percent) {
    const size_t index = static_cast<size_t>((values.size() - 1) * percent / 100);
    return values[index];
}
}

vector<string> engine::metReport(const Registry &registry, const Parsed &parsed) {
    lexRequire(parsed, {}, {"user", "scope"});
    if (parsed.has("user")) {
        if (parsed.has("scope") || parsed.pairs.size() != 1) throw ProtoError("ERR SYNTAX");
        const string uid = lexUser(parsed.pairs.at("user"));
        const User *user = registry.find(uid);
        if (user == nullptr) throw ProtoError("ERR NOT_FOUND");
        return {"REPORT user=" + uid + " score=" + to_string(domScore(*user)) +
                " duration=" + to_string(domDuration(user->bed, user->wake)) +
                " quality=" + to_string(user->quality) + " advice=" + domAdvice(*user)};
    }
    if (!parsed.has("scope") || parsed.pairs.at("scope") != "all") throw ProtoError("ERR SYNTAX");
    vector<int> scores;
    for (const auto &item : registry.users()) scores.push_back(domScore(item.second));
    if (scores.empty()) throw ProtoError("ERR EMPTY");
    sort(scores.begin(), scores.end());
    const i64 total = accumulate(scores.begin(), scores.end(), i64{0});
    const int mean = static_cast<int>(total / static_cast<i64>(scores.size()));
    const size_t middle = scores.size() / 2;
    const int median = scores.size() % 2 == 1 ? scores[middle] : (scores[middle - 1] + scores[middle]) / 2;
    int outliers = 0;
    for (int score : scores) if (abs(score - mean) >= 20) ++outliers;
    return {"REPORT users=" + to_string(scores.size()) + " logs=" + to_string(registry.totalLogs()) +
            " mean=" + to_string(mean) + " median=" + to_string(median) +
            " p90=" + to_string(percentile(scores, 90)) + " outliers=" + to_string(outliers)};
}
