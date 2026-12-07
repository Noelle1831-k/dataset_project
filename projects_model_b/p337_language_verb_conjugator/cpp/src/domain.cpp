#include "common.hpp"
#include <unordered_map>

namespace engine {
using namespace std;

static const unordered_map<string, vector<string>> TABLES = {
    {"es|PRESENT|ar", {"o", "as", "a", "amos", "ais", "an"}},
    {"es|PRESENT|er", {"o", "es", "e", "emos", "eis", "en"}},
    {"es|PRESENT|ir", {"o", "es", "e", "imos", "is", "en"}},
    {"es|PAST|ar", {"e", "aste", "o", "amos", "asteis", "aron"}},
    {"es|PAST|er", {"i", "iste", "io", "imos", "isteis", "ieron"}},
    {"es|PAST|ir", {"i", "iste", "io", "imos", "isteis", "ieron"}},
    {"fr|PRESENT|er", {"e", "es", "e", "ons", "ez", "ent"}},
    {"fr|PRESENT|ir", {"is", "is", "it", "issons", "issez", "issent"}},
    {"fr|PRESENT|re", {"s", "s", "", "ons", "ez", "ent"}},
    {"fr|PAST|er", {"ai", "as", "a", "ames", "ates", "erent"}},
    {"fr|PAST|ir", {"is", "is", "it", "imes", "ites", "irent"}},
    {"fr|PAST|re", {"is", "is", "it", "imes", "ites", "irent"}},
};

bool group_is_valid(const string &lang, const string &group) {
    if (lang == "es") return group == "ar" || group == "er" || group == "ir";
    if (lang == "fr") return group == "er" || group == "ir" || group == "re";
    return false;
}

string mastery(i64 score) {
    if (score >= 400) return "mastered";
    if (score >= 200) return "learning";
    return "new";
}

string conjugate(const Verb &verb, const string &tense, int person) {
    string key = verb.lang + "|" + tense + "|" + verb.group;
    auto it = TABLES.find(key);
    if (it == TABLES.end() || person < 1 || person > 6) throw LexError(Status::BadArg);
    return verb.stem + it->second[static_cast<size_t>(person - 1)];
}

i64 drill_gain(int person, int irregular) {
    return 120 - 15 * static_cast<i64>(abs(person - 3)) + (irregular ? 20 : 0);
}

Verb make_verb(const string &ident, const string &lemma, const string &lang,
               const string &group, const string &stem, int irregular) {
    Verb verb;
    verb.ident = ident;
    verb.lemma = lemma;
    verb.lang = lang;
    verb.group = group;
    verb.stem = stem;
    verb.irregular = irregular;
    return verb;
}
}
