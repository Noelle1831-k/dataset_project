#include "app.hpp"

namespace vst {
namespace {

Lines syntax_error() {
    return {fail("SYNTAX")};
}

}  // namespace

Lines new_project(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 5) {
        return syntax_error();
    }
    const std::string& pid = tokens[1];
    const std::string& src = tokens[2];
    const std::string& dst = tokens[3];
    if (!valid_id(pid) || !valid_lang(src) || !valid_lang(dst)) {
        return {fail("ARG")};
    }
    UIntResult duration = parse_uint(tokens[4], 1, 1000000000LL);
    if (duration.error != nullptr) {
        return {fail(duration.error)};
    }
    if (src == dst) {
        return {fail("LANG")};
    }
    if (store.find(pid) != nullptr) {
        return {fail("EXISTS")};
    }
    std::string error;
    Project* project =
        store.create(pid, src, dst, duration.value, error);
    if (project == nullptr) {
        return {fail(error.c_str())};
    }
    return {"OK NEW " + project->pid};
}

Lines add_cue(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() < 5) {
        return syntax_error();
    }
    const std::string& pid = tokens[1];
    if (!valid_id(pid)) {
        return {fail("ARG")};
    }
    Project* project = store.find(pid);
    if (project == nullptr) {
        return {fail("NO_PROJECT")};
    }
    UIntResult start = parse_uint(tokens[2], 0, project->duration - 1);
    if (start.error != nullptr) {
        return {fail(start.error)};
    }
    UIntResult end = parse_uint(tokens[3], 1, project->duration);
    if (end.error != nullptr) {
        return {fail(end.error)};
    }
    if (start.value >= end.value) {
        return {fail("RANGE")};
    }
    std::string text;
    if (!parse_text(tokens, 4, text)) {
        return {fail("TEXT")};
    }
    if (project->cues.size() >= static_cast<std::size_t>(MAX_CUES)) {
        return {fail("CAPACITY")};
    }
    record(*project);
    Cue& cue = project->add_cue(start.value, end.value, text);
    return {"OK CUE " + std::to_string(static_cast<long long>(cue.idx)) + " " +
            std::to_string(cue.start) + " " + std::to_string(cue.end)};
}

Lines set_translation(Store& store,
                      const std::vector<std::string>& tokens) {
    if (tokens.size() < 5) {
        return syntax_error();
    }
    const std::string& pid = tokens[1];
    if (!valid_id(pid)) {
        return {fail("ARG")};
    }
    Project* project = store.find(pid);
    if (project == nullptr) {
        return {fail("NO_PROJECT")};
    }
    UIntResult index = parse_uint(tokens[2], 1, MAX_ORD);
    if (index.error != nullptr) {
        return {fail(index.error)};
    }
    const std::string& lang = tokens[3];
    if (!valid_lang(lang)) {
        return {fail("LANG")};
    }
    std::string text;
    if (!parse_text(tokens, 4, text)) {
        return {fail("TEXT")};
    }
    Cue* cue = project->find_cue(static_cast<int>(index.value));
    if (cue == nullptr) {
        return {fail("NO_CUE")};
    }
    if (cue->translations.find(lang) == cue->translations.end() &&
        cue->translations.size() >= static_cast<std::size_t>(MAX_TRANS)) {
        return {fail("CAPACITY")};
    }
    record(*project);
    cue->translations[lang] = text;
    int score = cue_score(*cue, lang);
    return {"OK TR " + std::to_string(static_cast<long long>(cue->idx)) + " " +
            lang + " " + std::to_string(static_cast<long long>(score))};
}

Lines delete_cue(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 3) {
        return syntax_error();
    }
    const std::string& pid = tokens[1];
    if (!valid_id(pid)) {
        return {fail("ARG")};
    }
    Project* project = store.find(pid);
    if (project == nullptr) {
        return {fail("NO_PROJECT")};
    }
    UIntResult index = parse_uint(tokens[2], 1, MAX_ORD);
    if (index.error != nullptr) {
        return {fail(index.error)};
    }
    Cue* cue = project->find_cue(static_cast<int>(index.value));
    if (cue == nullptr) {
        return {fail("NO_CUE")};
    }
    record(*project);
    int idx = cue->idx;
    project->remove_cue(cue);
    return {"OK DEL " + std::to_string(static_cast<long long>(idx))};
}

}  // namespace vst
