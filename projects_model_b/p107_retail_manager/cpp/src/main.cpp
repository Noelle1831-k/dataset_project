#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool blankLine(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}

vector<string> handleFilter(const Args &args, OperationEngine &engine) {
    validateKeys(args, {}, {"min_price", "max_price", "sort", "order", "limit"});
    i64 minimum = decodeOptionalInt(args, "min_price", 0, 0, 100000);
    i64 maximum = decodeOptionalInt(args, "max_price", 100000, 0, 100000);
    if (minimum > maximum) throw CliError("RANGE", Status::BadArg);
    string sortKey = decodeChoice(args, "sort", {"price", "stock", "sold", "sku"}, "sku");
    string order = decodeChoice(args, "order", {"asc", "desc"}, "asc");
    i64 limit = decodeOptionalInt(args, "limit", 10, 1, 50);
    SearchResult result = scanCatalog(engine.registry.products(), engine.state.soldBySku,
                                      minimum, maximum, sortKey, order, limit);
    return renderFilter(result);
}

void dispatch(const Command &command, OperationEngine &engine, vector<string> &lines, bool &stop) {
    string name = command.name;
    const Args &args = command.args;
    if (name == "EXIT") {
        validateKeys(args, {}, {});
        lines.push_back("BYE");
        stop = true;
        return;
    }
    if (name == "INIT") {
        validateKeys(args, {"cash", "capacity", "staff"}, {});
        i64 cash = decodeInt(args, "cash", 0, MAX_CASH);
        i64 capacity = decodeInt(args, "capacity", 1, MAX_CAPACITY);
        i64 staff = decodeInt(args, "staff", 0, MAX_STAFF);
        lines.push_back(engine.initialize(cash, capacity, staff));
        return;
    }
    if (name != "STOCK" && name != "TICK" && name != "FILTER" && name != "ROLLBACK" && name != "REPORT") {
        throw CliError("SYNTAX", Status::BadArg);
    }
    engine.requireReady();
    if (name == "STOCK") {
        validateKeys(args, {"sku", "qty", "cost", "price"}, {});
        i64 qty = decodeInt(args, "qty", 1, 10000);
        i64 cost = decodeInt(args, "cost", 0, MAX_UNIT_VALUE);
        i64 price = decodeInt(args, "price", 1, MAX_UNIT_VALUE);
        lines.push_back(engine.stock(args.at("sku"), qty, cost, price));
    } else if (name == "TICK") {
        validateKeys(args, {"demand", "staff", "marketing"}, {});
        i64 demand = decodeInt(args, "demand", 0, 10000);
        i64 staff = decodeInt(args, "staff", 0, MAX_STAFF);
        i64 marketing = decodeInt(args, "marketing", 0, 10000);
        lines = engine.tick(demand, staff, marketing);
    } else if (name == "FILTER") {
        lines = handleFilter(args, engine);
    } else if (name == "ROLLBACK") {
        validateKeys(args, {"steps"}, {});
        i64 steps = decodeInt(args, "steps", 1, 1000);
        lines.push_back(engine.rollback(steps));
    } else {
        validateKeys(args, {}, {});
        lines.push_back(renderReport(engine.state, engine.registry));
    }
}
}

int main(void) {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        if (blankLine(raw)) continue;
        try {
            Command command = parseLine(raw);
            vector<string> lines;
            bool stop = false;
            dispatch(command, engine, lines, stop);
            for (const string &line : lines) cout << line << '\n';
            if (stop) return 0;
        } catch (const CliError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
