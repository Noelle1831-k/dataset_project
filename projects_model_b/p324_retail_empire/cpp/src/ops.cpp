#include "common.hpp"

namespace engine {
using namespace std;

namespace {
Result make_fail(const string &code) {
    Result result;
    result.code = code;
    return result;
}

Result make_ok(const string &line) {
    Result result;
    result.ok = true;
    result.line = line;
    return result;
}
} // namespace

Result ops_apply_mutation(Registry &reg, const Parsed &parsed,
                          Journal *journal, bool record) {
    const string &cmd = parsed.cmd;
    const vector<string> &args = parsed.args;
    if (cmd == "OPEN") {
        if (args.size() != 3) return make_fail("ARG");
        if (!lex_valid_id(args[0])) return make_fail("ID");
        if (!lex_valid_id(args[1])) return make_fail("REGION");
        i64 cash = 0;
        if (!lex_parse_i64(args[2], 10000, 1000000000, cash)) return make_fail("ARG");
        string code = reg.add(dom_make_store(args[0], args[1], cash));
        if (!code.empty()) return make_fail(code);
        if (record && journal != nullptr) journal->append(parsed);
        return make_ok("OK OPENED " + args[0] + " CASH=" + to_string(cash));
    }
    if (cmd == "BUY") {
        if (args.size() != 4) return make_fail("ARG");
        Store *store = reg.find(args[0]);
        if (store == nullptr) return make_fail("NOT_FOUND");
        if (!lex_valid_sku(args[1])) return make_fail("SKU");
        i64 qty = 0;
        i64 cost = 0;
        if (!lex_parse_i64(args[2], 1, 500, qty) ||
            !lex_parse_i64(args[3], 1, 1000000, cost)) return make_fail("ARG");
        Sku *item = dom_get_sku(*store, args[1]);
        i64 held = item == nullptr ? 0 : item->qty;
        if (held + qty > MAX_STOCK) return make_fail("RANGE");
        if (item == nullptr && store->items.size() >= static_cast<size_t>(MAX_SKUS)) {
            return make_fail("CAPACITY");
        }
        if (store->cash < qty * cost) return make_fail("FUNDS");
        dom_add_stock(*store, args[1], qty, cost);
        if (record && journal != nullptr) journal->append(parsed);
        return make_ok("OK BOUGHT " + args[0] + " " + args[1] + " QTY=" +
                       to_string(held + qty) + " CASH=" + to_string(store->cash));
    }
    if (cmd == "PRICE") {
        if (args.size() != 3) return make_fail("ARG");
        Store *store = reg.find(args[0]);
        if (store == nullptr) return make_fail("NOT_FOUND");
        Sku *item = dom_get_sku(*store, args[1]);
        if (item == nullptr) return make_fail("SKU");
        i64 price = 0;
        if (!lex_parse_i64(args[2], 1, 10000000, price)) return make_fail("PRICE");
        item->price = price;
        if (record && journal != nullptr) journal->append(parsed);
        return make_ok("OK PRICED " + args[0] + " " + args[1] + " PRICE=" +
                       to_string(price));
    }
    if (cmd == "CAMPAIGN") {
        if (args.size() != 4) return make_fail("ARG");
        Store *store = reg.find(args[0]);
        if (store == nullptr) return make_fail("NOT_FOUND");
        i64 budget = 0;
        i64 lift = 0;
        i64 days = 0;
        if (!lex_parse_i64(args[1], 100, 100000000, budget) ||
            !lex_parse_i64(args[2], 0, 4000, lift) ||
            !lex_parse_i64(args[3], 1, 30, days)) return make_fail("ARG");
        if (store->cash < budget) return make_fail("FUNDS");
        store->cash -= budget;
        store->lift_bps = max(store->lift_bps, lift);
        store->lift_days = max(store->lift_days, days);
        if (record && journal != nullptr) journal->append(parsed);
        return make_ok("OK CAMPAIGN " + args[0] + " LIFT=" + to_string(lift) +
                       " DAYS=" + to_string(days) + " CASH=" + to_string(store->cash));
    }
    if (cmd == "STEP") {
        if (args.size() != 1) return make_fail("ARG");
        i64 days = 0;
        if (!lex_parse_i64(args[0], 1, 30, days)) return make_fail("ARG");
        i64 revenue = 0;
        i64 units = 0;
        for (i64 day = 0; day < days; ++day) {
            for (Store *store : reg.ordered()) {
                pair<i64, i64> sold = dom_sell_day(*store);
                revenue += sold.first;
                units += sold.second;
                store->days += 1;
                if (store->lift_days > 0) {
                    store->lift_days -= 1;
                    if (store->lift_days == 0) store->lift_bps = 0;
                }
            }
        }
        i64 cash = 0;
        for (Store *store : reg.ordered()) cash += store->cash;
        if (record && journal != nullptr) journal->append(parsed);
        return make_ok("OK STEPPED DAYS=" + to_string(days) + " REVENUE=" +
                       to_string(revenue) + " UNITS=" + to_string(units) +
                       " CASH=" + to_string(cash));
    }
    return make_fail("STATE");
}

bool ops_rebuild(Registry &reg, const vector<JournalEntry> &entries) {
    reg.reset();
    for (const JournalEntry &entry : entries) {
        Parsed parsed;
        parsed.ok = true;
        parsed.cmd = entry.cmd;
        parsed.args = entry.args;
        if (!ops_apply_mutation(reg, parsed, nullptr, false).ok) return false;
    }
    return true;
}
} // namespace engine
