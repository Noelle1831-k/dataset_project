#include "common.hpp"

using namespace std;
using namespace engine;

Result engine::filter_projects(const Registry &registry,
                               const vector<string> &tokens) {
    Result result;
    set<string> choices = {"state", "style", "filter", "min_width", "max_width",
        "min_height", "max_height", "min_score", "max_score"};
    map<string, string> texts;
    map<string, i64> numbers;
    set<string> seen;
    for (const string &token : tokens) {
        KeyValue pair = parse_key_value(token);
        if (!pair.ok || seen.count(pair.key) > 0 || choices.count(pair.key) == 0) {
            result.status = Status::BadArg;
            return result;
        }
        seen.insert(pair.key);
        if (pair.key == "state" && (pair.value == "DRAFT" || pair.value == "READY")) {
            texts[pair.key] = pair.value;
        } else if (pair.key == "style" && (pair.value == "CLEAN"
            || pair.value == "BOLD" || pair.value == "VIVID")) {
            texts[pair.key] = pair.value;
        } else if (pair.key == "filter" && (pair.value == "NONE"
            || pair.value == "WARM" || pair.value == "COOL"
            || pair.value == "MONO")) {
            texts[pair.key] = pair.value;
        } else if (pair.key != "state" && pair.key != "style"
            && pair.key != "filter") {
            i64 number = 0;
            i64 ceiling = pair.key.find("score") != string::npos ? 10000 : 4096;
            if (!parse_int(pair.value, number)
                || !in_range(number, 0, ceiling)) {
                result.status = Status::BadArg;
                return result;
            }
            numbers[pair.key] = number;
        } else {
            result.status = Status::BadArg;
            return result;
        }
    }
    vector<Entity> selected;
    for (const Entity &item : registry.ordered()) {
        bool keep = true;
        if (texts.count("state") > 0 && item.state != texts.at("state")) keep = false;
        if (texts.count("style") > 0 && item.style != texts.at("style")) keep = false;
        if (texts.count("filter") > 0 && item.filter_name != texts.at("filter")) keep = false;
        if (numbers.count("min_width") > 0 && item.width < numbers.at("min_width")) keep = false;
        if (numbers.count("max_width") > 0 && item.width > numbers.at("max_width")) keep = false;
        if (numbers.count("min_height") > 0 && item.height < numbers.at("min_height")) keep = false;
        if (numbers.count("max_height") > 0 && item.height > numbers.at("max_height")) keep = false;
        if (numbers.count("min_score") > 0 && item.score < numbers.at("min_score")) keep = false;
        if (numbers.count("max_score") > 0 && item.score > numbers.at("max_score")) keep = false;
        if (keep) selected.push_back(item);
    }
    if (selected.empty()) {
        result.status = Status::Empty;
        return result;
    }
    sort(selected.begin(), selected.end(), [](const Entity &left, const Entity &right) {
        if (left.score != right.score) return left.score > right.score;
        return left.ident < right.ident;
    });
    for (const Entity &item : selected) {
        result.lines.push_back("ITEM id=" + item.ident + " width="
            + to_string(item.width) + " height=" + to_string(item.height)
            + " style=" + item.style + " filter=" + item.filter_name
            + " state=" + item.state + " score=" + to_string(item.score));
    }
    return result;
}

Result engine::leaderboard(const Registry &registry,
                           const vector<string> &tokens) {
    Result result;
    if (tokens.empty() || tokens.size() > 2) {
        result.status = Status::Syntax;
        return result;
    }
    i64 limit = 0;
    if (!parse_int(tokens[0], limit) || !in_range(limit, 1, 50)) {
        result.status = Status::BadArg;
        return result;
    }
    string sort_key = "score";
    if (tokens.size() == 2) {
        KeyValue pair = parse_key_value(tokens[1]);
        if (!pair.ok || pair.key != "sort"
            || (pair.value != "score" && pair.value != "area")) {
            result.status = Status::BadArg;
            return result;
        }
        sort_key = pair.value;
    }
    vector<Entity> ready;
    for (const Entity &item : registry.ordered()) {
        if (item.state == "READY") ready.push_back(item);
    }
    if (ready.empty()) {
        result.status = Status::Empty;
        return result;
    }
    sort(ready.begin(), ready.end(), [&sort_key](const Entity &left, const Entity &right) {
        if (sort_key == "score") {
            if (left.score != right.score) return left.score > right.score;
        } else {
            i64 left_area = static_cast<i64>(left.width) * left.height;
            i64 right_area = static_cast<i64>(right.width) * right.height;
            if (left_area != right_area) return left_area > right_area;
        }
        return left.ident < right.ident;
    });
    int count = min<int>(static_cast<int>(limit), static_cast<int>(ready.size()));
    for (int i = 0; i < count; ++i) {
        const Entity &item = ready[static_cast<size_t>(i)];
        i64 area = static_cast<i64>(item.width) * item.height;
        result.lines.push_back("RANK rank=" + to_string(i + 1) + " id="
            + item.ident + " score=" + to_string(item.score)
            + " area=" + to_string(area));
    }
    return result;
}
