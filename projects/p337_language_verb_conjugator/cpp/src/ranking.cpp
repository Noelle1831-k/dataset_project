#include "app.hpp"

static const int GROUP_WEIGHT[4] = {1, 2, 3, 5};

static const char *ENDINGS[4][5][6] = {
    {
        {"o", "as", "a", "amos", "ais", "an"},
        {"e", "aste", "o", "amos", "asteis", "aron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"aba", "abas", "aba", "abamos", "abais", "aban"},
        {"e", "es", "e", "emos", "eis", "en"},
    },
    {
        {"o", "es", "e", "emos", "eis", "en"},
        {"i", "iste", "io", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
    {
        {"o", "es", "e", "imos", "is", "en"},
        {"i", "iste", "io", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
    {
        {"o", "es", "e", "imos", "is", "en"},
        {"i", "iste", "o", "imos", "isteis", "ieron"},
        {"e", "as", "a", "emos", "eis", "an"},
        {"ia", "ias", "ia", "iamos", "iais", "ian"},
        {"a", "as", "a", "amos", "ais", "an"},
    },
};

int prefix_overlap(const std::string &form, const std::string &inf) {
    size_t limit = form.size();
    if (inf.size() < limit) {
        limit = inf.size();
    }
    size_t idx = 0;
    while (idx < limit) {
        if (form[idx] != inf[idx]) {
            break;
        }
        idx += 1;
    }
    return static_cast<int>(idx);
}

bool conjugate(const Verb &verb, const std::string &tense,
               const std::string &person, std::string &out) {
    const int ti = find_index(tense, TENSES);
    const int pi = find_index(person, PERSONS);
    if (ti < 0 || pi < 0) {
        return false;
    }
    const int slot = ti * PERSON_COUNT + pi;
    if (!verb.ovr[slot].empty()) {
        out = verb.ovr[slot];
        return true;
    }
    const int gi = find_index(verb.group, GROUPS);
    if (gi < 0) {
        return false;
    }
    const std::string base = (tense == "fut") ? verb.inf : verb.stem;
    out = base + ENDINGS[gi][ti][pi];
    return true;
}

int difficulty(const Verb &verb, const std::string &tense, const std::string &person) {
    std::string form;
    if (!conjugate(verb, tense, person, form)) {
        return -1;
    }
    const int ti = find_index(tense, TENSES);
    const int pi = find_index(person, PERSONS);
    int score = 10 * static_cast<int>(form.size()) + 3 * prefix_overlap(form, verb.inf);
    score += GROUP_WEIGHT[find_index(verb.group, GROUPS)];
    score += 5 * (ti + 1);
    if (!verb.ovr[ti * PERSON_COUNT + pi].empty()) {
        score += 7;
    }
    return score;
}

std::vector<RankRow> rank_verbs(const Store &store, const std::string &tense,
                                const std::string &person, int k) {
    std::vector<RankRow> rows;
    const std::vector<Verb> verbs = store.all_verbs();
    for (size_t i = 0; i < verbs.size(); i += 1) {
        std::string form;
        if (!conjugate(verbs[i], tense, person, form)) {
            continue;
        }
        RankRow row;
        row.vid = verbs[i].vid;
        row.score = difficulty(verbs[i], tense, person);
        row.form = form;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.form != b.form) {
            return a.form < b.form;
        }
        return a.vid < b.vid;
    });
    if (static_cast<int>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}
