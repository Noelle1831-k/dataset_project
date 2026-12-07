#include "common.h"

static const char *const TOOLS[] = {"mind", "flow", "diagram"};
static const char *const COLORS[] = {
    "red", "orange", "amber", "green", "teal",
    "blue", "indigo", "violet", "gray"
};

bool dom_tool_valid(const char *tool) {
    for (size_t i = 0; i < sizeof(TOOLS) / sizeof(TOOLS[0]); i += 1) {
        if (strcmp(TOOLS[i], tool) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_color_valid(const char *color) {
    for (size_t i = 0; i < sizeof(COLORS) / sizeof(COLORS[0]); i += 1) {
        if (strcmp(COLORS[i], color) == 0) {
            return true;
        }
    }
    return false;
}

void dom_build_notebook(Notebook *nb, const char *id, const char *title, const char *color) {
    memset(nb, 0, sizeof(*nb));
    snprintf(nb->id, sizeof(nb->id), "%s", id);
    snprintf(nb->title, sizeof(nb->title), "%s", title);
    snprintf(nb->color, sizeof(nb->color), "%s", color);
}

void dom_build_page(Page *page, const char *id, const char *nb, int64_t order,
                    const char *title) {
    memset(page, 0, sizeof(*page));
    snprintf(page->id, sizeof(page->id), "%s", id);
    snprintf(page->nb, sizeof(page->nb), "%s", nb);
    page->order = order;
    snprintf(page->title, sizeof(page->title), "%s", title);
}

void dom_build_idea(Idea *idea, const char *id, const char *page, const char *tool,
                    int64_t weight, const char *label, const char *color) {
    memset(idea, 0, sizeof(*idea));
    snprintf(idea->id, sizeof(idea->id), "%s", id);
    snprintf(idea->page, sizeof(idea->page), "%s", page);
    snprintf(idea->tool, sizeof(idea->tool), "%s", tool);
    idea->weight = weight;
    snprintf(idea->label, sizeof(idea->label), "%s", label);
    snprintf(idea->color, sizeof(idea->color), "%s", color);
    idea->seq = 0;
}

bool dom_idea_invariant(const Idea *idea) {
    if (!dom_tool_valid(idea->tool) || !dom_color_valid(idea->color)) {
        return false;
    }
    if (!lex_in_range(idea->weight, WEIGHT_MIN, WEIGHT_MAX)) {
        return false;
    }
    return idea->seq >= 1;
}

bool dom_page_invariant(const Page *page) {
    return lex_in_range(page->order, ORDER_MIN, ORDER_MAX);
}

void dom_with_updates(const Idea *idea, const IdeaUpdate *changes, Idea *out) {
    *out = *idea;
    if (changes->has_tool) {
        snprintf(out->tool, sizeof(out->tool), "%s", changes->tool);
    }
    if (changes->has_weight) {
        out->weight = changes->weight;
    }
    if (changes->has_label) {
        snprintf(out->label, sizeof(out->label), "%s", changes->label);
    }
    if (changes->has_color) {
        snprintf(out->color, sizeof(out->color), "%s", changes->color);
    }
}
