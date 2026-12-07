#include "app.hpp"

History::History() {
    stack.clear();
}

int History::depth() const {
    return (int)stack.size();
}

bool History::is_empty() const {
    return stack.size() == 0;
}

void History::push(const string &name, const map<string, Territory> &snap) {
    stack.push_back(make_pair(name, snap));
    if (stack.size() > 4096) {
        stack.erase(stack.begin());
    }
}

string History::undo(World &world) {
    if (stack.size() == 0) {
        return "";
    }
    pair<string, map<string, Territory>> entry = stack.back();
    stack.pop_back();
    world.restore(entry.second);
    return entry.first;
}
