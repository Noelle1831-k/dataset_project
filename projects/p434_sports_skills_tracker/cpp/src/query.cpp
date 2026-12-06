#include "app.hpp"

std::vector<std::string> list_lines(Store &store, const std::string *category) {
    std::vector<std::string> rows;
    std::vector<Skill> ordered = store.sorted_by_id();
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        const Skill &skill = ordered[i];
        if (category != NULL && skill.category != *category) {
            continue;
        }
        rows.push_back("L " + skill.sid + " " + skill.category + " " +
                       std::to_string(skill.difficulty) + " " +
                       std::to_string(progress_of(skill)) + " " + skill.status_name());
    }
    rows.push_back("END LIST " + std::to_string(rows.size()));
    return rows;
}

std::vector<std::string> search_lines(Store &store, const std::string &term) {
    std::vector<std::string> rows;
    std::vector<Skill> ordered = store.sorted_by_id();
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        const Skill &skill = ordered[i];
        if (skill.name.find(term) != std::string::npos ||
            skill.category.find(term) != std::string::npos) {
            rows.push_back("S " + skill.sid + " " + skill.name + " " + skill.category);
        }
    }
    rows.push_back("END SEARCH " + std::to_string(rows.size()));
    return rows;
}
