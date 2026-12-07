#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

string lower_text(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

string upper_text(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

}  // namespace

FilterSpec read_spec(const Fields &fields) {
    FilterSpec spec;
    for (const auto &entry : fields) {
        const string &key = entry.first;
        if (key == "lang") {
            spec.lang = upper_text(entry.second);
            if (!is_lang(spec.lang)) {
                throw Fault("BAD_ARG");
            }
            spec.has_lang = true;
        } else if (key == "class") {
            spec.cls = upper_text(entry.second);
            if (!is_class(spec.cls)) {
                throw Fault("BAD_ARG");
            }
            spec.has_class = true;
        } else if (key == "min_eff") {
            spec.min_eff = decode_int(entry.second, 0, 10000);
            spec.has_min = true;
        } else if (key == "max_eff") {
            spec.max_eff = decode_int(entry.second, 0, 10000);
            spec.has_max = true;
        } else if (key == "sort") {
            spec.sort = lower_text(entry.second);
            if (!is_sort(spec.sort)) {
                throw Fault("BAD_ARG");
            }
        } else if (key == "order") {
            string order = lower_text(entry.second);
            if (order != "asc" && order != "desc") {
                throw Fault("BAD_ARG");
            }
            spec.desc = order == "desc";
        } else {
            throw Fault("BAD_ARG");
        }
    }
    if (spec.has_min && spec.has_max && spec.min_eff > spec.max_eff) {
        throw Fault("BAD_ARG");
    }
    return spec;
}

bool accepts(const Record &record, const FilterSpec &spec) {
    i64 score = efficiency(record);
    if (spec.has_lang && record.lang != spec.lang) {
        return false;
    }
    if (spec.has_class && classify(record.time) != spec.cls) {
        return false;
    }
    if (spec.has_min && score < spec.min_eff) {
        return false;
    }
    if (spec.has_max && score > spec.max_eff) {
        return false;
    }
    return true;
}

i64 sort_value(const Record &record, const string &key) {
    if (key == "id") {
        return record.rid;
    }
    if (key == "eff") {
        return efficiency(record);
    }
    if (key == "time") {
        return record.time;
    }
    return record.space;
}

vector<Record> select(const vector<Record> &records, const FilterSpec &spec) {
    vector<Record> kept;
    for (const Record &record : records) {
        if (accepts(record, spec)) {
            kept.push_back(record);
        }
    }
    sort(kept.begin(), kept.end(), [&spec](const Record &left, const Record &right) {
        i64 delta = sort_value(left, spec.sort) - sort_value(right, spec.sort);
        if (spec.desc) {
            delta = -delta;
        }
        if (delta != 0) {
            return delta < 0;
        }
        return left.rid < right.rid;
    });
    return kept;
}

vector<Record> leaderboard(const vector<Record> &records, const string &metric, int top) {
    vector<Record> ranked = records;
    sort(ranked.begin(), ranked.end(), [&metric](const Record &left, const Record &right) {
        i64 primary = sort_value(right, metric) - sort_value(left, metric);
        if (primary != 0) {
            return primary < 0;
        }
        i64 secondary = efficiency(right) - efficiency(left);
        if (secondary != 0) {
            return secondary < 0;
        }
        if (left.time != right.time) {
            return left.time < right.time;
        }
        if (left.space != right.space) {
            return left.space < right.space;
        }
        return left.rid < right.rid;
    });
    if (static_cast<int>(ranked.size()) > top) {
        ranked.resize(static_cast<size_t>(top));
    }
    return ranked;
}

BoardArgs read_board_args(const Fields &fields) {
    BoardArgs args;
    if (!has_field(fields, "top")) {
        throw Fault("BAD_ARG");
    }
    args.top = static_cast<int>(decode_int(require_field(fields, "top"), 1, 1000));
    if (has_field(fields, "metric")) {
        args.metric = lower_text(require_field(fields, "metric"));
        if (!is_metric(args.metric)) {
            throw Fault("BAD_ARG");
        }
    }
    for (const auto &entry : fields) {
        if (entry.first != "top" && entry.first != "metric") {
            throw Fault("BAD_ARG");
        }
    }
    return args;
}

}  // namespace engine
