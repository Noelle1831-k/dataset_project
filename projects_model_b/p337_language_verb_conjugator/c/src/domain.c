#include "common.h"

typedef struct {
    const char *lang;
    const char *tense;
    const char *group;
    const char *endings[6];
} EndingRow;

static const EndingRow ROWS[] = {
    {"es", "PRESENT", "ar", {"o", "as", "a", "amos", "ais", "an"}},
    {"es", "PRESENT", "er", {"o", "es", "e", "emos", "eis", "en"}},
    {"es", "PRESENT", "ir", {"o", "es", "e", "imos", "is", "en"}},
    {"es", "PAST", "ar", {"e", "aste", "o", "amos", "asteis", "aron"}},
    {"es", "PAST", "er", {"i", "iste", "io", "imos", "isteis", "ieron"}},
    {"es", "PAST", "ir", {"i", "iste", "io", "imos", "isteis", "ieron"}},
    {"fr", "PRESENT", "er", {"e", "es", "e", "ons", "ez", "ent"}},
    {"fr", "PRESENT", "ir", {"is", "is", "it", "issons", "issez", "issent"}},
    {"fr", "PRESENT", "re", {"s", "s", "", "ons", "ez", "ent"}},
    {"fr", "PAST", "er", {"ai", "as", "a", "ames", "ates", "erent"}},
    {"fr", "PAST", "ir", {"is", "is", "it", "imes", "ites", "irent"}},
    {"fr", "PAST", "re", {"is", "is", "it", "imes", "ites", "irent"}},
};

bool dom_group_valid(const char *lang, const char *group) {
    if (strcmp(lang, "es") == 0) {
        return strcmp(group, "ar") == 0 || strcmp(group, "er") == 0 || strcmp(group, "ir") == 0;
    }
    if (strcmp(lang, "fr") == 0) {
        return strcmp(group, "er") == 0 || strcmp(group, "ir") == 0 || strcmp(group, "re") == 0;
    }
    return false;
}

const char *dom_mastery(int64_t score) {
    if (score >= 400) return "mastered";
    if (score >= 200) return "learning";
    return "new";
}

void dom_make_verb(Verb *out, const char *ident, const char *lemma,
                   const char *lang, const char *group, const char *stem,
                   int irregular) {
    memset(out, 0, sizeof(*out));
    snprintf(out->ident, sizeof(out->ident), "%s", ident);
    snprintf(out->lemma, sizeof(out->lemma), "%s", lemma);
    snprintf(out->lang, sizeof(out->lang), "%s", lang);
    snprintf(out->group, sizeof(out->group), "%s", group);
    snprintf(out->stem, sizeof(out->stem), "%s", stem);
    out->irregular = irregular;
}

bool dom_conjugate(const Verb *verb, const char *tense, int person,
                   char *out, size_t size) {
    if (person < 1 || person > 6) return false;
    for (size_t i = 0; i < sizeof(ROWS) / sizeof(ROWS[0]); ++i) {
        if (strcmp(ROWS[i].lang, verb->lang) == 0 &&
            strcmp(ROWS[i].tense, tense) == 0 &&
            strcmp(ROWS[i].group, verb->group) == 0) {
            int written = snprintf(out, size, "%s%s", verb->stem, ROWS[i].endings[person - 1]);
            return written >= 0 && (size_t)written < size;
        }
    }
    return false;
}

int64_t dom_gain(int person, int irregular) {
    int distance = person > 3 ? person - 3 : 3 - person;
    return 120 - 15 * (int64_t)distance + (irregular ? 20 : 0);
}
