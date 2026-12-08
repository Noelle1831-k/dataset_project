#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

string lowerText(const string& raw) {
    string text;
    text.reserve(raw.size());
    for (char ch : raw) {
        text.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    }
    return text;
}

string upperText(const string& raw) {
    string text;
    text.reserve(raw.size());
    for (char ch : raw) {
        text.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return text;
}

bool inList(const vector<string>& values, const string& wanted) {
    return find(values.begin(), values.end(), wanted) != values.end();
}

} // namespace

bool engine::idLess(const Quest& left, const Quest& right) {
    return left.id < right.id;
}

QueryFilters engine::parseFilters(const map<string, string>& fields) {
    for (const auto& entry : fields) {
        if (entry.first != "category" && entry.first != "status" && entry.first != "tag" &&
            entry.first != "min_progress" && entry.first != "max_progress" &&
            entry.first != "min_difficulty" && entry.first != "max_difficulty" &&
            entry.first != "sort" && entry.first != "order" && entry.first != "limit") {
            throw ProtocolError{"ARG"};
        }
    }
    QueryFilters filters;
    if (hasField(fields, "category")) {
        filters.category = upperText(fields.at("category"));
        if (!inList({"COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"}, filters.category)) {
            throw ProtocolError{"ENUM"};
        }
        filters.hasCategory = true;
    }
    if (hasField(fields, "status")) {
        filters.status = upperText(fields.at("status"));
        if (!inList({"ACTIVE", "PAUSED", "COMPLETE"}, filters.status)) {
            throw ProtocolError{"ENUM"};
        }
        filters.hasStatus = true;
    }
    if (hasField(fields, "tag")) {
        filters.tag = lowerText(fields.at("tag"));
        if (!validToken(filters.tag, 12)) {
            throw ProtocolError{"TAG"};
        }
        filters.hasTag = true;
    }
    if (hasField(fields, "min_progress")) {
        filters.lowProgress = decodeNonNegative(fields.at("min_progress"));
    }
    if (hasField(fields, "max_progress")) {
        filters.highProgress = decodeNonNegative(fields.at("max_progress"));
    }
    if (hasField(fields, "min_difficulty")) {
        filters.lowDifficulty = decodeNonNegative(fields.at("min_difficulty"));
    }
    if (hasField(fields, "max_difficulty")) {
        filters.highDifficulty = decodeNonNegative(fields.at("max_difficulty"));
    }
    if (filters.lowProgress > filters.highProgress || filters.highProgress > 10000) {
        throw ProtocolError{"RANGE"};
    }
    if (filters.lowDifficulty > filters.highDifficulty ||
        filters.lowDifficulty < 1 || filters.highDifficulty > 5) {
        throw ProtocolError{"RANGE"};
    }
    if (hasField(fields, "sort")) {
        filters.sortKey = lowerText(fields.at("sort"));
        if (!inList({"id", "progress", "score", "difficulty"}, filters.sortKey)) {
            throw ProtocolError{"ENUM"};
        }
    }
    if (hasField(fields, "order")) {
        filters.order = lowerText(fields.at("order"));
        if (filters.order != "asc" && filters.order != "desc") {
            throw ProtocolError{"ENUM"};
        }
    }
    if (hasField(fields, "limit")) {
        filters.limit = decodeNonNegative(fields.at("limit"));
        if (filters.limit < 1 || filters.limit > 100) {
            throw ProtocolError{"RANGE"};
        }
    }
    return filters;
}

namespace {

bool matches(const Quest& quest, const QueryFilters& criteria) {
    if (criteria.hasCategory && quest.category != criteria.category) {
        return false;
    }
    if (criteria.hasStatus && quest.status != criteria.status) {
        return false;
    }
    if (criteria.hasTag && find(quest.tags.begin(), quest.tags.end(), criteria.tag) == quest.tags.end()) {
        return false;
    }
    i64 progress = progressOf(quest);
    if (progress < criteria.lowProgress || progress > criteria.highProgress) {
        return false;
    }
    if (quest.difficulty < criteria.lowDifficulty || quest.difficulty > criteria.highDifficulty) {
        return false;
    }
    return true;
}

i64 primaryValue(const Quest& quest, const string& sortKey) {
    if (sortKey == "progress") {
        return progressOf(quest);
    }
    if (sortKey == "score") {
        return scoreOf(quest);
    }
    return quest.difficulty;
}

} // namespace

vector<Quest> engine::filterQuests(const vector<Quest>& quests, const map<string, string>& fields) {
    QueryFilters criteria = parseFilters(fields);
    vector<Quest> selected;
    for (const Quest& quest : quests) {
        if (matches(quest, criteria)) {
            selected.push_back(quest);
        }
    }
    sort(selected.begin(), selected.end(), [&criteria](const Quest& left, const Quest& right) {
        if (criteria.sortKey == "id") {
            return criteria.order == "desc" ? idLess(right, left) : idLess(left, right);
        }
        i64 leftValue = primaryValue(left, criteria.sortKey);
        i64 rightValue = primaryValue(right, criteria.sortKey);
        if (leftValue != rightValue) {
            return criteria.order == "desc" ? leftValue > rightValue : leftValue < rightValue;
        }
        return idLess(left, right);
    });
    if (static_cast<i64>(selected.size()) > criteria.limit) {
        selected.resize(static_cast<size_t>(criteria.limit));
    }
    return selected;
}

i64 engine::metricValue(const Quest& quest, const string& metric) {
    if (metric == "progress") {
        return progressOf(quest);
    }
    if (metric == "score") {
        return scoreOf(quest);
    }
    return quest.difficulty;
}

LeaderboardResult engine::leaderboard(const vector<Quest>& quests, const map<string, string>& fields) {
    for (const auto& entry : fields) {
        if (entry.first != "metric" && entry.first != "top") {
            throw ProtocolError{"ARG"};
        }
    }
    if (!hasField(fields, "metric")) {
        throw ProtocolError{"ARG"};
    }
    string metric = lowerText(fields.at("metric"));
    if (metric != "progress" && metric != "score" && metric != "difficulty") {
        throw ProtocolError{"ENUM"};
    }
    i64 top = hasField(fields, "top") ? decodeNonNegative(fields.at("top")) : 5;
    if (top < 1 || top > 20) {
        throw ProtocolError{"RANGE"};
    }
    vector<Quest> ranked = quests;
    sort(ranked.begin(), ranked.end(), [&metric](const Quest& left, const Quest& right) {
        i64 leftValue = metricValue(left, metric);
        i64 rightValue = metricValue(right, metric);
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        i64 leftProgress = progressOf(left);
        i64 rightProgress = progressOf(right);
        if (leftProgress != rightProgress) {
            return leftProgress > rightProgress;
        }
        return idLess(left, right);
    });
    if (static_cast<i64>(ranked.size()) > top) {
        ranked.resize(static_cast<size_t>(top));
    }
    return LeaderboardResult{ranked, metric};
}
