#include "../src/common.hpp"

using namespace std;
using namespace engine;

const string engine::WEAK = "WEAK";
const string engine::FAIR = "FAIR";
const string engine::STRONG = "STRONG";
const string engine::EXPIRED = "EXPIRED";
const i64 engine::MAX_LENGTH = 255;
const i64 engine::MAX_AGE = 36500;

bool engine::valid_label(const string& text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char ch : text) {
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 engine::strength_score(i64 length, i64 upper, i64 lower, i64 digits,
                           i64 symbols, i64 age) {
    vector<i64> parts{upper, lower, digits, symbols};
    i64 classes = 0;
    i64 variety = 0;
    for (i64 part : parts) {
        if (part > 0) {
            classes += 1;
            if (variety == 0 || part < variety) {
                variety = part;
            }
        }
    }
    variety = min(variety, static_cast<i64>(10));
    i64 raw = 180 * min(length, static_cast<i64>(40)) + 500 * classes
              + 120 * variety;
    raw = min(raw, static_cast<i64>(10000));
    i64 penalty = max(static_cast<i64>(0), age - 45) * 6;
    return max(static_cast<i64>(0), raw - penalty);
}

string engine::derive_status(i64 score, i64 age) {
    if (age > 90) {
        return EXPIRED;
    }
    if (score < 3500) {
        return WEAK;
    }
    if (score < 7000) {
        return FAIR;
    }
    return STRONG;
}

Record engine::build_record(const string& ident, const string& service,
                            i64 upper, i64 lower, i64 digits, i64 symbols,
                            i64 age, i64 version) {
    if (!valid_label(ident, static_cast<size_t>(32)) ||
        !valid_label(service, static_cast<size_t>(24))) {
        fail("ARG");
    }
    vector<i64> parts{upper, lower, digits, symbols};
    for (i64 part : parts) {
        if (part < 0 || part > MAX_LENGTH) {
            fail("RANGE");
        }
    }
    i64 length = upper + lower + digits + symbols;
    if (length < 1 || length > MAX_LENGTH || age < 0 || age > MAX_AGE) {
        fail("RANGE");
    }
    Record record;
    record.ident = ident;
    record.service = service;
    record.upper = upper;
    record.lower = lower;
    record.digits = digits;
    record.symbols = symbols;
    record.age = age;
    record.score = strength_score(length, upper, lower, digits, symbols, age);
    record.status = derive_status(record.score, age);
    record.version = version;
    record.active = true;
    return record;
}

bool engine::policy_ok(const Record& record) {
    i64 length = record.upper + record.lower + record.digits + record.symbols;
    i64 classes = 0;
    for (i64 part : {record.upper, record.lower, record.digits, record.symbols}) {
        if (part > 0) {
            classes += 1;
        }
    }
    return record.score >= 6000 && length >= 10 && classes >= 3
           && record.age <= 90;
}
