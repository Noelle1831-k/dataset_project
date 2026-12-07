#include "app.hpp"

using namespace std;

static string num(long long v) {
    stringstream ss;
    ss << v;
    return ss.str();
}

string addExpense(Store &st, int id, const string &cat, long long amount,
                  int day, vector<Action> &stack) {
    Item existing;
    if (getItem(st, id, existing)) {
        return "ERR DUP_ID";
    }
    Item item;
    item.id = id;
    item.category = cat;
    item.amount = amount;
    item.day = day;
    putItem(st, item);
    Action act;
    act.kind = "del";
    act.id = id;
    act.category = "";
    act.amount = 0;
    act.cents = 0;
    act.day = 0;
    pushAction(stack, act);
    return "OK ADD " + num(id);
}

string updateExpense(Store &st, int id, long long amount, int day,
                     vector<Action> &stack) {
    Item old;
    if (!getItem(st, id, old)) {
        return "ERR NO_ID";
    }
    Item updated;
    updated.id = id;
    updated.category = old.category;
    updated.amount = amount;
    updated.day = day;
    putItem(st, updated);
    Action act;
    act.kind = "restore";
    act.id = id;
    act.amount = old.amount;
    act.day = old.day;
    act.cents = 0;
    pushAction(stack, act);
    return "OK UPDATE " + num(id);
}

string delExpense(Store &st, int id, vector<Action> &stack) {
    Item old;
    if (!dropItem(st, id, old)) {
        return "ERR NO_ID";
    }
    Action act;
    act.kind = "recreate";
    act.id = old.id;
    act.category = old.category;
    act.amount = old.amount;
    act.day = old.day;
    act.cents = 0;
    pushAction(stack, act);
    return "OK DEL " + num(id);
}

string setCategoryBudget(Store &st, const string &cat, long long cents,
                         vector<Action> &stack) {
    long long prev = setBudget(st, cat, cents);
    Action act;
    act.kind = "rebudget";
    act.id = 0;
    act.category = cat;
    act.amount = 0;
    act.cents = prev;
    act.day = 0;
    pushAction(stack, act);
    return "OK BUDGET " + cat + " " + num(cents);
}

bool restoreAction(Store &st, const Action &act) {
    if (act.kind == "del") {
        Item dropped;
        dropItem(st, act.id, dropped);
        return true;
    }
    if (act.kind == "recreate") {
        Item item;
        item.id = act.id;
        item.category = act.category;
        item.amount = act.amount;
        item.day = act.day;
        putItem(st, item);
        return true;
    }
    if (act.kind == "restore") {
        Item current;
        if (getItem(st, act.id, current)) {
            current.amount = act.amount;
            current.day = act.day;
            putItem(st, current);
        }
        return true;
    }
    if (act.kind == "rebudget") {
        setBudget(st, act.category, act.cents);
        return true;
    }
    return false;
}
