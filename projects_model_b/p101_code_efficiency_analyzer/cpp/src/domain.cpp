#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

const char *kLangs[] = {"PY", "JS", "CPP", "C"};
const char *kClasses[] = {"LINEAR", "LOGLINEAR", "QUADRATIC", "CUBIC", "EXPONENTIAL"};
const char *kSorts[] = {"id", "eff", "time", "space"};
const char *kMetrics[] = {"eff", "time", "space"};

template <size_t N>
bool in_table(const char *(&table)[N], const string &value) {
    for (size_t i = 0; i < N; i += 1) {
        if (value == table[i]) {
            return true;
        }
    }
    return false;
}

}  // namespace

bool is_lang(const string &value) {
    return in_table(kLangs, value);
}

bool is_class(const string &value) {
    return in_table(kClasses, value);
}

bool is_sort(const string &value) {
    return in_table(kSorts, value);
}

bool is_metric(const string &value) {
    return in_table(kMetrics, value);
}

string classify(i64 ops) {
    if (ops <= 1024) {
        return "LINEAR";
    }
    if (ops <= 32768) {
        return "LOGLINEAR";
    }
    if (ops <= 262144) {
        return "QUADRATIC";
    }
    if (ops <= 2097152) {
        return "CUBIC";
    }
    return "EXPONENTIAL";
}

i64 efficiency(const Record &record) {
    i64 pen_time = record.time * 4000 / (record.time + 4096);
    if (pen_time > 4000) {
        pen_time = 4000;
    }
    i64 pen_space = record.space * 3000 / (record.space + 2048);
    if (pen_space > 3000) {
        pen_space = 3000;
    }
    i64 pen_loops = record.loops * 150;
    if (pen_loops > 1200) {
        pen_loops = 1200;
    }
    i64 pen_depth = record.depth * 75;
    if (pen_depth > 1200) {
        pen_depth = 1200;
    }
    i64 score = 10000 - (pen_time + pen_space + pen_loops + pen_depth);
    return score > 0 ? score : 0;
}

string verdict(i64 score) {
    if (score >= 8500) {
        return "OPTIMAL";
    }
    if (score >= 6500) {
        return "GOOD";
    }
    if (score >= 4000) {
        return "FAIR";
    }
    if (score > 0) {
        return "POOR";
    }
    return "CRITICAL";
}

i64 total_units(const Record &record) {
    return record.time + record.space;
}

Record build_record(i64 rid, const string &lang, i64 time, i64 space,
                    i64 loops, i64 depth, i64 seq) {
    if (rid < 1 || rid > 99999 || !is_lang(lang)) {
        throw Fault("BAD_ARG");
    }
    if (time < 1 || space < 0 || loops < 0 || depth < 0) {
        throw Fault("BAD_ARG");
    }
    Record record;
    record.rid = rid;
    record.lang = lang;
    record.time = time;
    record.space = space;
    record.loops = loops;
    record.depth = depth;
    record.seq = seq;
    return record;
}

}  // namespace engine
