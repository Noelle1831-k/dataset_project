#include "common.hpp"
#include <initializer_list>

namespace engine {
using namespace std;

SearchService::SearchService(Registry &registry) : registry_(registry) {}

void SearchService::validate_common(const Tokenized &input,
                                    initializer_list<const char *> extra) {
    for (const auto &item : input.pairs) {
        const string &key = item.first;
        if (key == "mode" || key == "lang" || key == "group" ||
            key == "irregular" || key == "min_score") continue;
        bool allowed = false;
        for (const char *name : extra) allowed = allowed || key == name;
        if (!allowed) throw LexError(Status::BadArg);
    }
    auto lang = input.pairs.find("lang");
    auto group = input.pairs.find("group");
    if (lang != input.pairs.end() && lang->second != "es" && lang->second != "fr") {
        throw LexError(Status::BadArg);
    }
    if (lang != input.pairs.end() && group != input.pairs.end() &&
        !group_is_valid(lang->second, group->second)) {
        throw LexError(Status::BadArg);
    }
}

Result SearchService::filter(const Tokenized &input) {
    try {
        validate_common(input, {});
        auto lang = input.pairs.find("lang");
        auto group = input.pairs.find("group");
        bool has_irregular = input.pairs.count("irregular") > 0;
        bool has_minimum = input.pairs.count("min_score") > 0;
        int irregular = has_irregular ? parse_integer(input, "irregular", 0, 1) : 0;
        int minimum = has_minimum ? parse_integer(input, "min_score", 0, 100000) : 0;
        vector<string> matches;
        for (const auto &item : registry_.records) {
            const Verb &verb = item.second;
            if (lang != input.pairs.end() && verb.lang != lang->second) continue;
            if (group != input.pairs.end() && verb.group != group->second) continue;
            if (has_irregular && verb.irregular != irregular) continue;
            if (has_minimum && verb.score < minimum) continue;
            matches.push_back(verb.ident);
        }
        sort(matches.begin(), matches.end());
        string joined;
        for (size_t i = 0; i < matches.size(); ++i) {
            if (i) joined += ",";
            joined += matches[i];
        }
        return {true, {"OK FILTER n=" + to_string(matches.size()) + " ids=" + joined}};
    } catch (const LexError &error) {
        return {false, {"ERR " + status_code(error.code)}};
    }
}

Result SearchService::rank(const Tokenized &input) {
    try {
        validate_common(input, {"k"});
        if (input.pairs.count("k") == 0) throw LexError(Status::BadArg);
        int limit = parse_integer(input, "k", 1, 50);
        auto lang = input.pairs.find("lang");
        auto group = input.pairs.find("group");
        vector<const Verb *> candidates;
        for (const auto &item : registry_.records) {
            const Verb &verb = item.second;
            if (lang != input.pairs.end() && verb.lang != lang->second) continue;
            if (group != input.pairs.end() && verb.group != group->second) continue;
            candidates.push_back(&verb);
        }
        sort(candidates.begin(), candidates.end(), [](const Verb *left, const Verb *right) {
            if (left->score != right->score) return left->score > right->score;
            return left->ident < right->ident;
        });
        if (static_cast<int>(candidates.size()) > limit) {
            candidates.resize(static_cast<size_t>(limit));
        }
        string joined;
        for (size_t i = 0; i < candidates.size(); ++i) {
            if (i) joined += ",";
            joined += candidates[i]->ident;
        }
        return {true, {"OK RANK n=" + to_string(candidates.size()) + " ids=" + joined}};
    } catch (const LexError &error) {
        return {false, {"ERR " + status_code(error.code)}};
    }
}

Result SearchService::view(const Tokenized &input) {
    try {
        validate_common(input, {"id", "tense"});
        if (input.pairs.count("id") == 0) throw LexError(Status::BadArg);
        const string ident = input.pairs.at("id");
        if (!valid_id(ident)) throw LexError(Status::BadArg);
        const string tense = input.pairs.count("tense") ? input.pairs.at("tense") : "PRESENT";
        if (tense != "PRESENT" && tense != "PAST") throw LexError(Status::BadArg);
        const Verb *verb = registry_.get(ident);
        if (verb == nullptr) return {false, {"ERR NOT_FOUND"}};
        vector<string> lines;
        lines.push_back("OK VIEW id=" + verb->ident + " verb=" + verb->lemma +
                        " lang=" + verb->lang + " group=" + verb->group +
                        " mastery=" + mastery(verb->score));
        for (int person = 1; person <= 6; ++person) {
            lines.push_back("FORM person=" + to_string(person) + " tense=" + tense +
                            " value=" + conjugate(*verb, tense, person));
        }
        return {true, lines};
    } catch (const LexError &error) {
        return {false, {"ERR " + status_code(error.code)}};
    }
}

Result SearchService::handle(const Tokenized &input) {
    auto mode = input.pairs.find("mode");
    if (mode != input.pairs.end()) {
        if (mode->second == "filter") return filter(input);
        if (mode->second == "rank") return rank(input);
        if (mode->second == "view") return view(input);
    }
    return {false, {"ERR ARG"}};
}
}
