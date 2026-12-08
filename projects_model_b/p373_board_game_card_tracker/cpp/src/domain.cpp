#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const map<string, i64> &weights() {
    static const map<string, i64> table = {
        {"MINT", 1000}, {"NEAR_MINT", 850}, {"EXCELLENT", 700},
        {"GOOD", 450}, {"PLAYED", 200}};
    return table;
}
}  // namespace

const vector<string> &engine::conditionNames() {
    static const vector<string> names = {"MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED"};
    return names;
}

i64 engine::conditionWeight(const string &condition) {
    auto found = weights().find(condition);
    if (found == weights().end()) {
        throw Failure{"ARG"};
    }
    return found->second;
}

string engine::normalizeCondition(const string &raw) {
    string condition = raw;
    for (char &ch : condition) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    conditionWeight(condition);
    return condition;
}

i64 Card::score() const {
    return qty * value * conditionWeight(condition) / 1000;
}

string Card::line() const {
    ostringstream out;
    out << "CARD id=" << id << " name=" << name << " qty=" << qty
        << " cond=" << condition << " folder=" << folder << " tag=" << tag
        << " value=" << value << " score=" << score();
    return out.str();
}

Card engine::buildCard(const vector<string> &args) {
    if (args.size() != 6 && args.size() != 7) {
        throw Failure{"SYNTAX"};
    }
    Card card;
    card.id = decodeToken(args[0]);
    card.name = decodeToken(args[1]);
    card.qty = decodeInt(args[2], 1, 999);
    card.condition = normalizeCondition(args[3]);
    card.folder = decodeToken(args[4]);
    card.tag = decodeToken(args[5]);
    card.value = decodeInt(args.size() == 7 ? args[6] : "10", 0, 9999);
    return card;
}

Card engine::applyField(const Card &card, const string &field, const string &raw) {
    Card next = card;
    if (field == "qty") {
        next.qty = decodeInt(raw, 1, 999);
    } else if (field == "value") {
        next.value = decodeInt(raw, 0, 9999);
    } else if (field == "condition") {
        next.condition = normalizeCondition(raw);
    } else if (field == "folder") {
        next.folder = decodeToken(raw);
    } else if (field == "tag") {
        next.tag = decodeToken(raw);
    } else {
        throw Failure{"UNKNOWN"};
    }
    return next;
}
