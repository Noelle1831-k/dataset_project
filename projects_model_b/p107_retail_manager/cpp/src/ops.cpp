#include "common.hpp"

using namespace std;
using namespace engine;

void OperationEngine::requireReady() {
    if (!state.ready) throw CliError("STATE", Status::BadArg);
}

string OperationEngine::initialize(i64 cash, i64 capacity, i64 staff) {
    state = StoreState(cash, capacity, staff);
    state.ready = true;
    registry = ProductRegistry();
    journal_.reset(state, registry);
    return "OK INIT cash=" + to_string(cash) + " capacity=" + to_string(capacity)
        + " staff=" + to_string(staff) + " day=0";
}

string OperationEngine::stock(const string &sku, i64 qty, i64 cost, i64 price) {
    string key = sku;
    for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (!validSku(key)) throw CliError("ARG", Status::BadArg);
    i64 total = registry.totalStock();
    if (total + qty > state.capacity) throw CliError("CAPACITY", Status::BadArg);
    i64 outlay = qty * cost;
    if (outlay > state.cash) throw CliError("FUNDS", Status::BadArg);
    state.cash -= outlay;
    Product product = registry.restock(key, qty, cost, price);
    journal_.commit(state, registry);
    total += qty;
    return "OK STOCK sku=" + product.sku + " stock=" + to_string(total)
        + " cash=" + to_string(state.cash);
}

vector<string> OperationEngine::tick(i64 demand, i64 staff, i64 marketing) {
    requireReady();
    vector<Product> products = registry.products();
    vector<i64> scores;
    i64 totalScore = 0;
    for (const Product &product : products) {
        i64 score = 10000 / product.price;
        scores.push_back(score);
        totalScore += score;
    }
    i64 effective = demand + staff * 10 + marketing / 100;
    i64 revenue = 0;
    i64 cogs = 0;
    i64 soldUnits = 0;
    for (size_t index = 0; index < products.size(); ++index) {
        Product &product = products[index];
        i64 potential = totalScore > 0 ? effective * scores[index] / totalScore : 0;
        i64 sold = std::min(product.qty, potential);
        product.qty -= sold;
        soldUnits += sold;
        revenue += sold * product.price;
        cogs += sold * product.cost;
        state.soldBySku[product.sku] += sold;
        registry.put(product);
    }
    i64 expenses = cogs + staff * 500 + marketing + 1000;
    state.day += 1;
    state.staff = staff;
    state.cash += revenue - expenses;
    state.revenue += revenue;
    state.expense += expenses;
    state.unitsSold += soldUnits;
    journal_.commit(state, registry);
    vector<string> lines;
    lines.push_back("OK TICK day=" + to_string(state.day) + " sold=" + to_string(soldUnits)
        + " revenue=" + to_string(revenue) + " profit=" + to_string(revenue - expenses)
        + " cash=" + to_string(state.cash));
    if (state.cash < 0) lines.push_back("ALERT low_cash");
    if (registry.totalStock() < state.capacity / 10) lines.push_back("ALERT low_stock");
    return lines;
}

string OperationEngine::rollback(i64 steps) {
    requireReady();
    Snapshot restored = journal_.rollback(steps);
    state = restored.state;
    registry = restored.registry;
    return "OK ROLLBACK day=" + to_string(state.day) + " cash=" + to_string(state.cash)
        + " stock=" + to_string(registry.totalStock()) + " cursor=" + to_string(journal_.cursor());
}
