#include "common.hpp"
using namespace std;
using namespace engine;

int Registry::capacity_left(const string& kind) const {
    if (kind == "notebook") {
        return NB_CAP - static_cast<int>(notebooks.size());
    }
    if (kind == "page") {
        return PAGE_CAP - static_cast<int>(pages.size());
    }
    return IDEA_CAP - static_cast<int>(ideas.size());
}

const Notebook* Registry::notebook(const string& id) const {
    auto found = notebooks.find(id);
    return found == notebooks.end() ? nullptr : &found->second;
}

const Page* Registry::page(const string& id) const {
    auto found = pages.find(id);
    return found == pages.end() ? nullptr : &found->second;
}

const Idea* Registry::idea(const string& id) const {
    auto found = ideas.find(id);
    return found == ideas.end() ? nullptr : &found->second;
}

void Registry::add_notebook(const Notebook& nb) {
    notebooks[nb.nb_id] = nb;
}

void Registry::add_page(const Page& page_value) {
    pages[page_value.page_id] = page_value;
}

void Registry::add_idea(Idea idea_value) {
    seq += 1;
    idea_value.seq = seq;
    ideas[idea_value.idea_id] = idea_value;
}

vector<Page> Registry::pages_of(const string& nb_id) const {
    vector<Page> rows;
    for (const auto& entry : pages) {
        if (entry.second.nb_id == nb_id) {
            rows.push_back(entry.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Page& left, const Page& right) {
        if (left.order != right.order) {
            return left.order < right.order;
        }
        return left.page_id < right.page_id;
    });
    return rows;
}

vector<Idea> Registry::page_ideas(const string& page_id) const {
    vector<Idea> rows;
    for (const auto& entry : ideas) {
        if (entry.second.page_id == page_id) {
            rows.push_back(entry.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Idea& left, const Idea& right) {
        if (left.seq != right.seq) {
            return left.seq < right.seq;
        }
        return left.idea_id < right.idea_id;
    });
    return rows;
}

vector<Idea> Registry::ideas_of(const string& nb_id) const {
    set<string> page_ids;
    for (const Page& page_value : pages_of(nb_id)) {
        page_ids.insert(page_value.page_id);
    }
    vector<Idea> rows;
    for (const auto& entry : ideas) {
        if (page_ids.count(entry.second.page_id) != 0) {
            rows.push_back(entry.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Idea& left, const Idea& right) {
        if (left.seq != right.seq) {
            return left.seq < right.seq;
        }
        return left.idea_id < right.idea_id;
    });
    return rows;
}

int Registry::remove_idea(const string& id) {
    ideas.erase(id);
    return 1;
}

int Registry::remove_page(const string& id) {
    const vector<Idea> victims = page_ideas(id);
    for (const Idea& victim : victims) {
        ideas.erase(victim.idea_id);
    }
    pages.erase(id);
    return 1 + static_cast<int>(victims.size());
}

int Registry::remove_notebook(const string& id) {
    int total = 0;
    for (const Page& page_value : pages_of(id)) {
        total += remove_page(page_value.page_id);
    }
    notebooks.erase(id);
    return total + 1;
}

Registry Registry::clone() const {
    Registry twin = *this;
    return twin;
}
