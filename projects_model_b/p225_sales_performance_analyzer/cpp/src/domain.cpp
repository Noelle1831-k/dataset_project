#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kRegions = {"NORTH", "SOUTH", "EAST", "WEST"};
const vector<string> kStatuses = {"OPEN", "CLOSED", "REFUNDED"};

}  // namespace

Deal engine::dom_build(const Fields &fields) {
    Deal deal;
    deal.id = lex_name(fields.at("id"), "id");
    deal.rep = lex_name(fields.at("rep"), "rep");
    deal.region = lex_choice(fields.at("region"), kRegions, "region");
    deal.amount = lex_int(fields.at("amount"), 0, kMaxAmount, "amount");
    deal.units = static_cast<int>(lex_int(fields.at("units"), 1, kMaxUnits, "units"));
    deal.status = "OPEN";
    return deal;
}

Deal engine::dom_clone(const Deal &deal) {
    Deal copy;
    copy.id = deal.id;
    copy.rep = deal.rep;
    copy.region = deal.region;
    copy.amount = deal.amount;
    copy.units = deal.units;
    copy.status = deal.status;
    return copy;
}

void engine::dom_assert_status(const Deal &deal, const string &expected) {
    if (deal.status != expected) {
        throw Err("ERR BAD_STATE");
    }
}

int engine::dom_region_rank(const string &region) {
    for (size_t index = 0; index < kRegions.size(); index += 1) {
        if (kRegions[index] == region) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

int engine::dom_status_weight(const string &status) {
    for (size_t index = 0; index < kStatuses.size(); index += 1) {
        if (kStatuses[index] == status) {
            return static_cast<int>(index);
        }
    }
    return -1;
}
