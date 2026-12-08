#include "common.hpp"

namespace engine {

using namespace std;

vector<string> search_presets(Registry &registry, const string &category,
                              i64 minimum_bp) {
    vector<const Filter *> selected;
    for (const Filter *preset : registry.filter_ptrs()) {
        bool category_ok = category == "ALL" || preset->category == category;
        if (category_ok && preset->strength_bp >= minimum_bp) {
            selected.push_back(preset);
        }
    }
    sort(selected.begin(), selected.end(),
         [](const Filter *left, const Filter *right) {
             if (left->strength_bp != right->strength_bp) {
                 return left->strength_bp > right->strength_bp;
             }
             return left->filter_id < right->filter_id;
         });
    vector<i64> strengths;
    for (const Filter *preset : selected) {
        strengths.push_back(preset->strength_bp);
    }
    vector<string> lines;
    lines.push_back(render_search_header(static_cast<i64>(selected.size()), strengths));
    if (selected.empty()) {
        lines.push_back("EMPTY");
        return lines;
    }
    for (const Filter *preset : selected) {
        lines.push_back(format_filter_line(*preset, registry.usage(preset->filter_id)));
    }
    return lines;
}

}  // namespace engine
