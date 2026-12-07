#include "app.hpp"

#include <algorithm>
#include <cctype>

namespace vst {
namespace {

int count_words(const std::string& text) {
    int words = 0;
    bool inside = false;
    for (char ch : text) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (std::isspace(uch) != 0) {
            inside = false;
        } else if (!inside) {
            words += 1;
            inside = true;
        }
    }
    return words;
}

}  // namespace

Lines stats(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 2) {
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
    const std::size_t count = project->cues.size();
    if (count == 0) {
        return {"STATS 0 0 0 0 0 0 0 0"};
    }

    std::vector<long long> durations;
    durations.reserve(count);
    long long total = 0;
    int translated = 0;
    int words = 0;
    for (const Cue& cue : project->cues) {
        long long duration = cue.end - cue.start;
        durations.push_back(duration);
        total += duration;
        if (cue.translations.find(project->dst) != cue.translations.end()) {
            translated += 1;
        }
        words += count_words(cue.text);
    }
    std::sort(durations.begin(), durations.end());
    long long mean = total / static_cast<long long>(count);
    long long median = durations[(count - 1) / 2];
    long long coverage =
        static_cast<long long>(translated) * 10000 /
        static_cast<long long>(count);
    int best_score = 0;
    const Cue* best = best_cue(*project, project->dst, best_score);
    long long best_idx =
        best == nullptr ? 0 : static_cast<long long>(best->idx);

    return {"STATS " + std::to_string(static_cast<long long>(count)) + " " +
            std::to_string(static_cast<long long>(translated)) + " " +
            std::to_string(coverage) + " " + std::to_string(mean) + " " +
            std::to_string(median) + " " +
            std::to_string(static_cast<long long>(words)) + " " +
            std::to_string(best_idx) + " " +
            std::to_string(static_cast<long long>(best_score))};
}

}  // namespace vst
