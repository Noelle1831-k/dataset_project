#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool key_allowed(const string &key) {
    static const vector<string> keys = {
        "id", "dept", "owner", "status", "date_from", "date_to",
        "min_duration", "max_duration", "min_actions"
    };
    for (const string &candidate : keys) {
        if (candidate == key) {
            return true;
        }
    }
    return false;
}

bool id_less(const string &left, const string &right) {
    return left < right;
}

}  // namespace

FilterCriteria engine::compile_filters(const Args &args) {
    FilterCriteria criteria;
    for (const auto &entry : args) {
        if (!key_allowed(entry.first)) {
            throw ProtocolError(Status::BadArg, "unknown-filter");
        }
    }
    for (const auto &entry : args) {
        const string &key = entry.first;
        const string &text = entry.second;
        if (key == "id") {
            criteria.id = valid_name(text, 32);
        } else if (key == "dept") {
            criteria.dept = valid_name(text, 32);
        } else if (key == "owner") {
            criteria.owner = valid_name(text, 32);
        } else if (key == "status") {
            if (text != "draft" && text != "held" && text != "closed") {
                throw ProtocolError(Status::BadArg, "bad-status");
            }
            criteria.status = text;
        } else if (key == "date_from") {
            criteria.date_from = parse_date(text);
        } else if (key == "date_to") {
            criteria.date_to = parse_date(text);
        } else {
            i64 value = parse_int(text, 0, 1600);
            if (key == "min_duration") {
                criteria.min_duration = value;
            } else if (key == "max_duration") {
                criteria.max_duration = value;
            } else {
                criteria.min_actions = value;
            }
        }
    }
    if (criteria.date_from && criteria.date_to &&
        *criteria.date_from > *criteria.date_to) {
        throw ProtocolError(Status::Range, "date-window");
    }
    if (criteria.min_duration && criteria.max_duration &&
        *criteria.min_duration > *criteria.max_duration) {
        throw ProtocolError(Status::Range, "duration-window");
    }
    return criteria;
}

bool engine::matches(const Record &record, const FilterCriteria &criteria) {
    if (criteria.id && record.id != *criteria.id) {
        return false;
    }
    if (criteria.dept && record.dept != *criteria.dept) {
        return false;
    }
    if (criteria.owner && record.owner != *criteria.owner) {
        return false;
    }
    if (criteria.status && record.status != *criteria.status) {
        return false;
    }
    if (criteria.date_from && record.date < *criteria.date_from) {
        return false;
    }
    if (criteria.date_to && record.date > *criteria.date_to) {
        return false;
    }
    if (criteria.min_duration && record.duration < *criteria.min_duration) {
        return false;
    }
    if (criteria.max_duration && record.duration > *criteria.max_duration) {
        return false;
    }
    if (criteria.min_actions && record.actions < *criteria.min_actions) {
        return false;
    }
    return true;
}

vector<Record> engine::filter_records(const vector<Record> &records, const Args &args) {
    FilterCriteria criteria = compile_filters(args);
    vector<Record> selected;
    for (const Record &record : records) {
        if (matches(record, criteria)) {
            selected.push_back(record);
        }
    }
    sort(selected.begin(), selected.end(), [](const Record &left, const Record &right) {
        if (left.date != right.date) {
            return left.date < right.date;
        }
        return id_less(left.id, right.id);
    });
    return selected;
}

i64 engine::metric_value(const Record &record, const string &metric) {
    if (metric == "score") {
        return record.score();
    }
    if (metric == "density") {
        return record.density();
    }
    if (metric == "attendance") {
        return record.attendees;
    }
    return record.duration;
}

RankResult engine::leaderboard(const vector<Record> &records, const Args &args) {
    for (const auto &entry : args) {
        if (entry.first != "metric" && entry.first != "k" && entry.first != "dept") {
            throw ProtocolError(Status::BadArg, "leaderboard-arguments");
        }
    }
    if (!has_arg(args, "metric") || !has_arg(args, "k")) {
        throw ProtocolError(Status::BadArg, "leaderboard-arguments");
    }
    string metric = *find_arg(args, "metric");
    if (metric != "score" && metric != "density" &&
        metric != "attendance" && metric != "duration") {
        throw ProtocolError(Status::BadArg, "bad-metric");
    }
    i64 k = parse_int(*find_arg(args, "k"), 1, 20);
    string dept;
    bool has_dept = false;
    if (const string *value = find_arg(args, "dept")) {
        dept = valid_name(*value, 24);
        has_dept = true;
    }
    vector<RankedRow> pool;
    for (const Record &record : records) {
        if (!has_dept || record.dept == dept) {
            pool.push_back(RankedRow{record, metric_value(record, metric)});
        }
    }
    sort(pool.begin(), pool.end(), [](const RankedRow &left, const RankedRow &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return id_less(left.record.id, right.record.id);
    });
    size_t wanted = min(static_cast<size_t>(k), pool.size());
    vector<RankedRow> top(pool.begin(), pool.begin() + static_cast<long>(wanted));
    RankResult result;
    result.metric = metric;
    result.count = wanted;
    result.rows = top;
    return result;
}
