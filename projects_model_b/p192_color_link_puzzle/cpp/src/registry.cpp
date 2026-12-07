#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset() {
    chains_.clear();
    next_seq_ = 1;
}

Link Registry::add(int color, int size, i64 score, int combo) {
    Link link = dom_link(next_seq_, color, size, score, combo);
    chains_[link.id] = link;
    ++next_seq_;
    return link;
}

const Link *Registry::get(const string &id) const {
    auto found = chains_.find(id);
    return found == chains_.end() ? nullptr : &found->second;
}

void Registry::remove_last(const string &id) {
    chains_.erase(id);
    if (next_seq_ > 1) --next_seq_;
}

vector<Link> Registry::all_links() const {
    vector<Link> links;
    links.reserve(chains_.size());
    for (const auto &entry : chains_) links.push_back(entry.second);
    sort(links.begin(), links.end(), [](const Link &a, const Link &b) { return a.seq < b.seq; });
    return links;
}

int Registry::count() const {
    return static_cast<int>(chains_.size());
}

int Registry::total_size() const {
    int total = 0;
    for (const auto &entry : chains_) total += entry.second.size;
    return total;
}

i64 Registry::total_score() const {
    i64 total = 0;
    for (const auto &entry : chains_) total += entry.second.score;
    return total;
}
