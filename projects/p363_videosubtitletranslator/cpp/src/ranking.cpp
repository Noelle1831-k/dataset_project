#include "app.hpp"

#include <algorithm>

namespace vst {

int text_score(const std::string& text) {
    int words = 0;
    int letters = 0;
    int vowels = 0;
    int digits = 0;
    bool inside = false;
    for (char ch : text) {
        if (ch == ' ') {
            inside = false;
            continue;
        }
        if (!inside) {
            words += 1;
            inside = true;
        }
        char low = ch;
        if (ch >= 'A' && ch <= 'Z') {
            low = static_cast<char>(ch - 'A' + 'a');
        }
        if (low >= 'a' && low <= 'z') {
            letters += 1;
            if (low == 'a' || low == 'e' || low == 'i' || low == 'o' ||
                low == 'u') {
                vowels += 1;
            }
        } else if (ch >= '0' && ch <= '9') {
            digits += 1;
        }
    }
    int value = words * 40 + letters * 2 + vowels * 3 - digits * 8;
    return value > 0 ? value : 0;
}

int cue_score(const Cue& cue, const std::string& lang) {
    std::map<std::string, std::string>::const_iterator it =
        cue.translations.find(lang);
    if (it == cue.translations.end()) {
        return 0;
    }
    return text_score(it->second);
}

std::vector<const Cue*> rank_cues(const std::vector<const Cue*>& cues,
                                  const std::string& lang, std::size_t limit) {
    std::vector<const Cue*> ordered = cues;
    std::sort(ordered.begin(), ordered.end(),
              [&lang](const Cue* left, const Cue* right) {
                  int left_score = cue_score(*left, lang);
                  int right_score = cue_score(*right, lang);
                  if (left_score != right_score) {
                      return left_score > right_score;
                  }
                  if (left->start != right->start) {
                      return left->start < right->start;
                  }
                  return left->idx < right->idx;
              });
    if (ordered.size() > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

const Cue* best_cue(const Project& project, const std::string& lang,
                    int& score) {
    const Cue* best = nullptr;
    int best_score = -1;
    for (const Cue& cue : project.cues) {
        int value = cue_score(cue, lang);
        if (value > best_score) {
            best = &cue;
            best_score = value;
        } else if (value == best_score && best != nullptr) {
            if (cue.start < best->start ||
                (cue.start == best->start && cue.idx < best->idx)) {
                best = &cue;
            }
        }
    }
    score = best_score < 0 ? 0 : best_score;
    return best;
}

}  // namespace vst
