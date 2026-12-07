#include "common.hpp"
using namespace std;
using namespace engine;

constexpr size_t LIMIT = 300;

size_t Registry::size() const {
    return items.size();
}

Expression* Registry::get(const string& id) {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

const Expression* Registry::get(const string& id) const {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& id) const {
    return items.find(id) != items.end();
}

bool Registry::add(const Expression& expr) {
    if (contains(expr.id) || items.size() >= LIMIT) return false;
    items.emplace(expr.id, expr);
    return true;
}

bool Registry::replace(const Expression& expr) {
    if (!contains(expr.id)) return false;
    items[expr.id] = expr;
    return true;
}

bool Registry::remove(const string& id) {
    return items.erase(id) > 0;
}

vector<Expression> Registry::snapshot() const {
    vector<Expression> frame;
    frame.reserve(items.size());
    for (const auto& entry : items) frame.push_back(entry.second);
    return frame;
}

void Registry::restore(const vector<Expression>& frame) {
    items.clear();
    for (const Expression& expr : frame) items[expr.id] = expr;
}

vector<Expression> Registry::ordered() const {
    vector<Expression> result;
    result.reserve(items.size());
    for (const auto& entry : items) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Expression& left, const Expression& right) {
        return left.id < right.id;
    });
    return result;
}
