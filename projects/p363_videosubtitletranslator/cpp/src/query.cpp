#include "app.hpp"

namespace vst {

Lines view(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 6) {
        return {fail("SYNTAX")};
    }
    const std::string& pid = tokens[1];
    if (!valid_id(pid)) {
        return {fail("ARG")};
    }
    Project* project = store.find(pid);
    if (project == nullptr) {
        return {fail("NO_PROJECT")};
    }
    const std::string& lang = tokens[2];
    if (!valid_lang(lang)) {
        return {fail("LANG")};
    }
    UIntResult start = parse_uint(tokens[3], 0, 1000000000LL);
    if (start.error != nullptr) {
        return {fail(start.error)};
    }
    UIntResult end = parse_uint(tokens[4], 0, 1000000000LL);
    if (end.error != nullptr) {
        return {fail(end.error)};
    }
    if (start.value >= end.value) {
        return {fail("RANGE")};
    }
    UIntResult limit = parse_uint(tokens[5], 1, 20);
    if (limit.error != nullptr) {
        return {fail(limit.error)};
    }

    std::vector<const Cue*> matched;
    for (const Cue& cue : project->cues) {
        if (cue.start < end.value && cue.end > start.value) {
            matched.push_back(&cue);
        }
    }
    std::vector<const Cue*> chosen = rank_cues(
        matched, lang, static_cast<std::size_t>(limit.value));

    Lines lines;
    lines.push_back("VIEW " +
                    std::to_string(static_cast<long long>(matched.size())) + " " +
                    std::to_string(static_cast<long long>(chosen.size())));
    for (const Cue* cue : chosen) {
        std::map<std::string, std::string>::const_iterator it =
            cue->translations.find(lang);
        const std::string& text =
            it == cue->translations.end() ? cue->text : it->second;
        int score = cue_score(*cue, lang);
        lines.push_back(
            "ROW " + std::to_string(static_cast<long long>(cue->idx)) + " " +
            std::to_string(cue->start) + " " + std::to_string(cue->end) + " " +
            std::to_string(static_cast<long long>(score)) + " " + text);
    }
    return lines;
}

}  // namespace vst
