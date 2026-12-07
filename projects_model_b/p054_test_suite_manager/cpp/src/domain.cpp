#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> &status_words() {
    static const vector<string> words{"PENDING", "PASS", "FAIL", "SKIP", "BLOCK"};
    return words;
}

i64 priority_weight(int priority) {
    static const i64 weights[5] = {10000, 8000, 6000, 4000, 2000};
    if (priority < 1 || priority > 5) {
        return 0;
    }
    return weights[priority - 1];
}

i64 status_factor(const string &status) {
    if (status == "PASS") {
        return 100;
    }
    if (status == "SKIP") {
        return 50;
    }
    if (status == "BLOCK") {
        return 25;
    }
    return 0;
}

i64 TestCase::score() const {
    return priority_weight(priority) * status_factor(status) / 100;
}

TestCase build_case(const string &id, const string &suite, const string &priority_token,
                    const string &duration_token) {
    if (!is_name(id) || !is_name(suite)) {
        throw LexError{"ARG"};
    }
    i64 priority = decode_int(priority_token, kPriorityMin, kPriorityMax);
    i64 duration = decode_int(duration_token, 0, kDurationMax);
    TestCase item;
    item.id = id;
    item.suite = suite;
    item.priority = static_cast<int>(priority);
    item.duration_ms = duration;
    item.status = "PENDING";
    item.attempts = 0;
    return item;
}

TestCase restore_case(const TestCase &record) {
    TestCase item;
    item.id = record.id;
    item.suite = record.suite;
    item.priority = record.priority;
    item.duration_ms = record.duration_ms;
    item.status = record.status;
    item.attempts = record.attempts;
    return item;
}

string decode_status(const string &token) {
    return decode_choice(token, status_words());
}

}  // namespace engine
