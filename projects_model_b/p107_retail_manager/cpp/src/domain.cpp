#include "common.hpp"

using namespace std;
using namespace engine;

StoreState StoreState::clone() const {
    StoreState other(cash, capacity, staff);
    other.ready = ready;
    other.day = day;
    other.revenue = revenue;
    other.expense = expense;
    other.unitsSold = unitsSold;
    other.soldBySku = soldBySku;
    return other;
}

bool engine::validSku(const string &sku) {
    if (sku.empty() || sku.size() > 16) return false;
    for (char ch : sku) {
        if (!islower(static_cast<unsigned char>(ch)) && !isdigit(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

i64 engine::truncDiv(i64 numerator, i64 denominator) {
    if (denominator <= 0) return 0;
    if (numerator < 0) return -(std::llabs(numerator) / denominator);
    return numerator / denominator;
}
