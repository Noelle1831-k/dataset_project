#include "app.hpp"

Action::Action(const std::string &action_kind, int note_id, const std::string &old_title,
               const std::string &old_tag, int old_score, int first, int second)
    : kind(action_kind), id(note_id), title(old_title), tag(old_tag), score(old_score),
      a(first), b(second), neighbors() {}

History::History() : items() {}

void History::push(const Action &action) {
    if (static_cast<int>(items.size()) >= 4000) {
        items.erase(items.begin());
    }
    items.push_back(action);
}

bool History::pop(Action &out) {
    if (items.empty()) {
        return false;
    }
    out = items.back();
    items.pop_back();
    return true;
}

bool History::empty() const {
    return items.empty();
}
