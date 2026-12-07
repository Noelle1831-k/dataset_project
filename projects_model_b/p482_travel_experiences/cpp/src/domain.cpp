#include "common.hpp"

namespace engine {

using namespace std;

namespace {
const i64 kBP = 10000;
const i64 kDurationMax = 100000;
const i64 kCostMax = 10000000;
const i64 kSlotsMax = 10000;
const vector<string> kThemes = {"adventure", "culture", "cuisine", "nature", "wellness"};
const vector<string> kStatuses = {"active", "paused"};
const vector<string> kRegisterFields = {"id", "name", "theme", "duration", "cost", "region", "slots"};
}  // namespace

i64 Experience::rating_bp() const {
    if (rating_count == 0) {
        return 0;
    }
    return (rating_sum * kBP) / rating_count;
}

bool Experience::active() const {
    return status == "active";
}

i64 Experience::apply_booking(i64 guests) {
    i64 total = cost * guests;
    slots -= guests;
    revenue += total;
    bookings += 1;
    return total;
}

i64 Experience::add_review(i64 rating) {
    rating_sum += rating;
    rating_count += 1;
    return rating_bp();
}

Experience build_experience(const FieldMap &values) {
    for (const auto &entry : values.entries) {
        if (find(kRegisterFields.begin(), kRegisterFields.end(), entry.first) == kRegisterFields.end()) {
            throw Fault("EXTRA_ARG");
        }
    }
    for (const auto &key : kRegisterFields) {
        if (!values.has(key)) {
            throw Fault("BAD_FIELD");
        }
    }
    Experience exp;
    exp.ident = parse_word(values.get("id"), 1, 32, ID_ALPHABET, "BAD_ID");
    exp.name = parse_word(values.get("name"), 1, 40, WORD_ALPHABET, "BAD_FIELD");
    exp.region = parse_word(values.get("region"), 1, 24, WORD_ALPHABET, "BAD_FIELD");
    exp.theme = parse_choice(values.get("theme"), kThemes, "BAD_THEME");
    exp.duration = parse_range(values.get("duration"), 1, kDurationMax);
    exp.cost = parse_range(values.get("cost"), 0, kCostMax);
    exp.slots = parse_range(values.get("slots"), 0, kSlotsMax);
    exp.status = "active";
    return exp;
}

UpdateValue validate_update(const string &key, const string &raw) {
    UpdateValue value;
    if (key == "cost") {
        value.number = parse_range(raw, 0, kCostMax);
        return value;
    }
    if (key == "slots") {
        value.number = parse_range(raw, 0, kSlotsMax);
        return value;
    }
    if (key == "duration") {
        value.number = parse_range(raw, 1, kDurationMax);
        return value;
    }
    if (key == "status") {
        value.textual = true;
        value.text = parse_choice(raw, kStatuses, "BAD_STATUS");
        return value;
    }
    throw Fault("BAD_FIELD");
}

}  // namespace engine
