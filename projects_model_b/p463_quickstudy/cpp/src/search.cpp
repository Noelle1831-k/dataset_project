#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string lowered(const string &text) {
    string out = text;
    for (char &ch : out) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return out;
}

}  // namespace

bool engine::matches(const Summary &record, const Criteria &criteria) {
    if (criteria.has_category && record.category != criteria.category) {
        return false;
    }
    if (criteria.has_term && lowered(record.title).find(criteria.term) ==
                                 string::npos) {
        return false;
    }
    if (criteria.has_min_rating && record.rating < criteria.min_rating) {
        return false;
    }
    if (criteria.has_max_rating && record.rating > criteria.max_rating) {
        return false;
    }
    if (criteria.has_min_minutes && record.minutes < criteria.min_minutes) {
        return false;
    }
    if (criteria.has_max_minutes && record.minutes > criteria.max_minutes) {
        return false;
    }
    return true;
}

bool engine::compareRecords(const Summary &left, const Summary &right) {
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    if (left.minutes != right.minutes) {
        return left.minutes < right.minutes;
    }
    return left.sid < right.sid;
}

vector<Summary> engine::filterRecords(const vector<Summary> &records,
                                      const Criteria &criteria) {
    vector<Summary> kept;
    for (const Summary &record : records) {
        if (matches(record, criteria)) {
            kept.push_back(record);
        }
    }
    sort(kept.begin(), kept.end(), compareRecords);
    return kept;
}

vector<Summary> engine::leaderboard(const vector<Summary> &records,
                                    size_t limit) {
    vector<Summary> ordered = records;
    sort(ordered.begin(), ordered.end(), compareRecords);
    if (limit < ordered.size()) {
        ordered.resize(limit);
    }
    return ordered;
}
