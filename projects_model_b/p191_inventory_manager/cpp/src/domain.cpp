#include "common.hpp"

namespace engine {
using namespace std;

i64 Item::value() const {
    return stock * unit_cost;
}

Item Item::clone() const {
    Item copy;
    copy.sku = sku;
    copy.price = price;
    copy.unit_cost = unit_cost;
    copy.reorder = reorder;
    copy.stock = stock;
    copy.received = received;
    copy.sold = sold;
    copy.stockouts = stockouts;
    return copy;
}

string validateSku(const string &sku) {
    if (sku.empty() || static_cast<int>(sku.size()) > SKU_MAX) {
        throw EngineError(Status::Arg);
    }
    for (char ch : sku) {
        unsigned char byte = static_cast<unsigned char>(ch);
        if (!(isalnum(byte) || ch == '_' || ch == '-')) {
            throw EngineError(Status::Arg);
        }
    }
    return sku;
}

Item buildItem(const string &sku, i64 price, i64 cost, i64 reorder) {
    validateSku(sku);
    if (price < 0 || cost < 0 || reorder < 0) {
        throw EngineError(Status::Arg);
    }
    Item item;
    item.sku = sku;
    item.price = price;
    item.unit_cost = cost;
    item.reorder = reorder;
    return item;
}

string stockStatus(const Item &item) {
    if (item.stock == 0) {
        return "OUT";
    }
    if (item.stock <= item.reorder) {
        return "LOW";
    }
    return "OK";
}

i64 weightedCost(i64 stock, i64 oldCost, i64 qty, i64 incomingCost) {
    i64 totalUnits = stock + qty;
    if (totalUnits == 0) {
        return 0;
    }
    return (stock * oldCost + qty * incomingCost) / totalUnits;
}

}  // namespace engine
