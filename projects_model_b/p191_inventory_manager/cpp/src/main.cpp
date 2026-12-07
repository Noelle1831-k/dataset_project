#include "common.hpp"

namespace engine {
using namespace std;

namespace {

string itemLine(const string &prefix, const Item &item) {
    ostringstream out;
    out << prefix << " sku=" << item.sku
        << " stock=" << item.stock
        << " cost=" << item.unit_cost
        << " price=" << item.price
        << " reorder=" << item.reorder
        << " value=" << item.value()
        << " status=" << stockStatus(item);
    return out.str();
}

bool handleLine(OperationEngine &engine, const string &line,
                vector<string> &lines) {
    LexRequest request;
    if (!parseRequest(line, request)) {
        return false;
    }
    const string &command = request.command;
    if (command == "EXIT" || command == "QUIT") {
        validateFields(request.fields, {}, {});
        return true;
    }
    if (command == "INIT") {
        validateFields(request.fields, {"capacity", "budget"}, {"capacity", "budget"});
        i64 capacity = parseIntStrict(request.get("capacity"), 0, MAX_UNITS);
        i64 budget = parseIntStrict(request.get("budget"), 0, MAX_MONEY);
        engine.reset(capacity, budget);
        lines.push_back("OK INIT capacity=" + to_string(capacity) +
                        " budget=" + to_string(budget));
        return false;
    }
    if (command == "ADD") {
        vector<string> allowed = {"sku", "price", "cost", "reorder"};
        validateFields(request.fields, allowed, allowed);
        i64 price = parseIntStrict(request.get("price"), 0, MAX_MONEY);
        i64 cost = parseIntStrict(request.get("cost"), 0, MAX_MONEY);
        i64 reorder = parseIntStrict(request.get("reorder"), 0, MAX_UNITS);
        Item item = engine.add(request.get("sku"), price, cost, reorder);
        lines.push_back("OK ADD sku=" + item.sku + " price=" + to_string(item.price) +
                        " cost=" + to_string(item.unit_cost) +
                        " reorder=" + to_string(item.reorder));
        return false;
    }
    if (command == "RECEIVE") {
        validateFields(request.fields, {"sku", "qty", "unit_cost"}, {"sku", "qty"});
        i64 qty = parseIntStrict(request.get("qty"), 1, MAX_UNITS);
        i64 incomingValue = 0;
        const i64 *incoming = nullptr;
        if (request.has("unit_cost")) {
            incomingValue = parseIntStrict(request.get("unit_cost"), 0, MAX_MONEY);
            incoming = &incomingValue;
        }
        Item item = engine.receive(request.get("sku"), qty, incoming);
        lines.push_back("OK RECEIVE sku=" + item.sku + " qty=" + to_string(qty) +
                        " stock=" + to_string(item.stock) +
                        " unit_cost=" + to_string(item.unit_cost) +
                        " cash=" + to_string(engine.state.cash));
        return false;
    }
    if (command == "SELL") {
        validateFields(request.fields, {"sku", "qty", "price"}, {"sku", "qty"});
        i64 qty = parseIntStrict(request.get("qty"), 1, MAX_UNITS);
        i64 priceValue = 0;
        const i64 *price = nullptr;
        if (request.has("price")) {
            priceValue = parseIntStrict(request.get("price"), 0, MAX_MONEY);
            price = &priceValue;
        }
        SellResult result = engine.sell(request.get("sku"), qty, price);
        lines.push_back("OK SELL sku=" + result.item.sku + " qty=" + to_string(qty) +
                        " sold=" + to_string(result.filled) +
                        " stock=" + to_string(result.item.stock) +
                        " revenue=" + to_string(result.earned) +
                        " stockout=" + to_string(result.shortfall));
        return false;
    }
    if (command == "FILTER") {
        validateFields(request.fields, {"min_stock", "max_stock", "sort", "top"}, {});
        i64 low = request.has("min_stock") ?
            parseIntStrict(request.get("min_stock"), 0, MAX_UNITS) : 0;
        i64 high = request.has("max_stock") ?
            parseIntStrict(request.get("max_stock"), 0, MAX_UNITS) : MAX_UNITS;
        if (low > high) {
            throw EngineError(Status::Range);
        }
        string sortKey = request.has("sort") ? request.get("sort") : "sku";
        if (sortKey != "stock" && sortKey != "value" && sortKey != "sku") {
            throw EngineError(Status::Arg);
        }
        i64 topValue = request.has("top") ?
            parseIntStrict(request.get("top"), 1, 1000) : 1000;
        engine.ensureActive();
        vector<Item> matches = filterItems(engine.registry, low, high, sortKey,
                                           static_cast<size_t>(topValue));
        lines.push_back("OK FILTER count=" + to_string(matches.size()));
        for (const Item &item : matches) {
            lines.push_back(itemLine("ITEM", item));
        }
        return false;
    }
    if (command == "ROLLBACK") {
        validateFields(request.fields, {"steps"}, {"steps"});
        i64 steps = parseIntStrict(request.get("steps"), 1, 100000);
        size_t remaining = engine.rollback(steps);
        lines.push_back("OK ROLLBACK steps=" + to_string(steps) +
                        " remaining=" + to_string(remaining));
        return false;
    }
    if (command == "REPORT") {
        validateFields(request.fields, {"sku", "top"}, {});
        if (request.has("sku") && request.has("top")) {
            throw EngineError(Status::Arg);
        }
        engine.ensureActive();
        Summary summary = evaluate(engine.registry, engine.state);
        lines.push_back(reportLine(summary));
        if (request.has("sku")) {
            const Item &item = engine.registry.get(request.get("sku"));
            lines.push_back(itemLine("SKU", item) + " received=" +
                            to_string(item.received) + " sold=" +
                            to_string(item.sold) + " stockouts=" +
                            to_string(item.stockouts) + " service_bps=" +
                            to_string(serviceScore(item)));
        } else if (request.has("top")) {
            i64 topValue = parseIntStrict(request.get("top"), 1, 1000);
            vector<pair<i64, const Item *>> ranked =
                leaderboard(engine.registry, static_cast<size_t>(topValue));
            for (size_t index = 0; index < ranked.size(); ++index) {
                const pair<i64, const Item *> &row = ranked[index];
                lines.push_back("RANK rank=" + to_string(index + 1) +
                                " sku=" + row.second->sku +
                                " score=" + to_string(row.first) +
                                " sold=" + to_string(row.second->sold) +
                                " received=" + to_string(row.second->received) +
                                " stock=" + to_string(row.second->stock));
            }
        }
        return false;
    }
    throw EngineError(Status::Command);
}

}  // namespace

int run() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        try {
            vector<string> lines;
            bool stop = handleLine(engine, line, lines);
            for (const string &output : lines) {
                cout << output << '\n';
            }
            if (stop) {
                return 0;
            }
        } catch (const EngineError &error) {
            cout << "ERR " << statusCode(error.status()) << '\n';
        } catch (...) {
            cout << "ERR STATE\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
