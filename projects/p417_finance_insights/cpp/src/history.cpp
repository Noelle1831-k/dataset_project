#include "app.hpp"

using namespace std;

ActionEntry::ActionEntry() : kind(""), id(0), has_before(false), before{0, 'I', 0, "", 0} {}

void ActionHistory::recordAdd(int ident) {
    ActionEntry entry;
    entry.kind = "ADD";
    entry.id = ident;
    entry.has_before = false;
    actions.push_back(entry);
}

void ActionHistory::recordChange(const string &kind, const Tx &before) {
    ActionEntry entry;
    entry.kind = kind;
    entry.id = before.id;
    entry.has_before = true;
    entry.before = before;
    actions.push_back(entry);
}

bool ActionHistory::undo(ActionEntry &entry) {
    if (actions.empty()) {
        return false;
    }
    entry = actions.back();
    actions.pop_back();
    return true;
}

int ActionHistory::depth() const {
    return static_cast<int>(actions.size());
}
