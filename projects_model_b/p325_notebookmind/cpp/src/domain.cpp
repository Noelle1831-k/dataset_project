#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::tool_valid(const string& tool) {
    return find(TOOLS.begin(), TOOLS.end(), tool) != TOOLS.end();
}

bool engine::color_valid(const string& color) {
    return find(COLORS.begin(), COLORS.end(), color) != COLORS.end();
}

Notebook engine::build_notebook(const string& id, const string& title, const string& color) {
    Notebook nb;
    nb.nb_id = id;
    nb.title = title;
    nb.color = color;
    return nb;
}

Page engine::build_page(const string& id, const string& nb, i64 order, const string& title) {
    Page page;
    page.page_id = id;
    page.nb_id = nb;
    page.order = order;
    page.title = title;
    return page;
}

Idea engine::build_idea(const string& id, const string& page, const string& tool,
                        i64 weight, const string& label, const string& color) {
    Idea idea;
    idea.idea_id = id;
    idea.page_id = page;
    idea.tool = tool;
    idea.weight = weight;
    idea.label = label;
    idea.color = color;
    idea.seq = 0;
    return idea;
}

bool engine::idea_invariant(const Idea& idea) {
    if (!tool_valid(idea.tool) || !color_valid(idea.color)) {
        return false;
    }
    if (!in_range(idea.weight, WEIGHT_MIN, WEIGHT_MAX)) {
        return false;
    }
    return idea.seq >= 1;
}

bool engine::page_invariant(const Page& page) {
    return in_range(page.order, ORDER_MIN, ORDER_MAX);
}

Idea engine::with_updates(const Idea& idea, const IdeaUpdate& changes) {
    Idea merged = idea;
    if (changes.has_tool) {
        merged.tool = changes.tool;
    }
    if (changes.has_weight) {
        merged.weight = changes.weight;
    }
    if (changes.has_label) {
        merged.label = changes.label;
    }
    if (changes.has_color) {
        merged.color = changes.color;
    }
    return merged;
}
