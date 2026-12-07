#include "common.hpp"

using namespace std;
using namespace engine;

Expense engine::makeExpense(const string &recordId, const string &category,
                            i64 amount, int essential) {
    if (!isValidEssential(essential)) {
        throw ProtocolError("DOMAIN");
    }
    Expense item;
    item.recordId = recordId;
    item.category = category;
    item.amount = amount;
    item.essential = essential;
    return item;
}

bool engine::isValidEssential(int flag) {
    return flag == ESSENTIAL || flag == OPTIONAL;
}

string engine::budgetStatus(i64 total, i64 budget) {
    if (budget <= 0) {
        return "UNSET";
    }
    if (total > budget) {
        return "OVER";
    }
    if (total == budget) {
        return "EXACT";
    }
    return "UNDER";
}
