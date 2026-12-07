#include "common.hpp"

namespace engine {
using namespace std;

static Result failure(Status code) {
    return {false, {"ERR " + status_code(code)}};
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Result OperationEngine::create(const Tokenized &input) {
    try {
        require_keys(input, {"id", "verb", "lang", "group", "stem", "irregular"});
        const string ident = input.pairs.at("id");
        if (!valid_id(ident) || !valid_word(input.pairs.at("verb"))) {
            throw LexError(Status::BadArg);
        }
        const string lang = input.pairs.at("lang");
        const string group = input.pairs.at("group");
        const string stem = input.pairs.at("stem");
        if (!valid_word(stem, 1) || !group_is_valid(lang, group)) {
            throw LexError(Status::BadArg);
        }
        int irregular = parse_integer(input, "irregular", 0, 1);
        RegistrySnapshot before = registry_.snapshot();
        Verb verb = make_verb(ident, input.pairs.at("verb"), lang, group, stem, irregular);
        if (!registry_.add(verb)) throw LexError(Status::Duplicate);
        journal_.record("REGISTER", before);
        return {true, {"OK REGISTER id=" + ident}};
    } catch (const LexError &error) {
        return failure(error.code);
    }
}

Result OperationEngine::drill(const Tokenized &input) {
    try {
        require_keys(input, {"id", "tense", "person"});
        const string ident = input.pairs.at("id");
        const string tense = input.pairs.at("tense");
        int person = parse_integer(input, "person", 1, 6);
        if (!valid_id(ident) || (tense != "PRESENT" && tense != "PAST")) {
            throw LexError(Status::BadArg);
        }
        Verb *verb = registry_.get(ident);
        if (verb == nullptr) return {false, {"ERR NOT_FOUND"}};
        string form = conjugate(*verb, tense, person);
        RegistrySnapshot before = registry_.snapshot();
        verb->score += drill_gain(person, verb->irregular);
        verb->drills += 1;
        string line = "OK CONJ id=" + ident + " form=" + form +
                      " score=" + to_string(verb->score) +
                      " mastery=" + mastery(verb->score);
        journal_.record("CONJUGATE", before);
        return {true, {line}};
    } catch (const LexError &error) {
        return failure(error.code);
    }
}

Result OperationEngine::update(const Tokenized &input) {
    try {
        require_keys(input, {"id", "field", "value"});
        const string ident = input.pairs.at("id");
        string field = input.pairs.at("field");
        string value = input.pairs.at("value");
        if (field != "verb" && field != "lang" && field != "group" &&
            field != "stem" && field != "irregular") {
            throw LexError(Status::BadArg);
        }
        Verb *verb = registry_.get(ident);
        if (verb == nullptr) return {false, {"ERR NOT_FOUND"}};
        if (field == "verb" && !valid_word(value, 2)) throw LexError(Status::BadArg);
        if (field == "stem" && !valid_word(value, 1)) throw LexError(Status::BadArg);
        int int_value = 0;
        if (field == "irregular") int_value = parse_integer(input, "value", 0, 1);
        if (field == "lang" && !group_is_valid(value, verb->group)) {
            throw LexError(Status::BadArg);
        }
        if (field == "group" && !group_is_valid(verb->lang, value)) {
            throw LexError(Status::BadArg);
        }
        RegistrySnapshot before = registry_.snapshot();
        if (field == "verb") verb->lemma = value;
        else if (field == "lang") verb->lang = value;
        else if (field == "group") verb->group = value;
        else if (field == "stem") verb->stem = value;
        else verb->irregular = int_value;
        journal_.record("UPDATE", before);
        return {true, {"OK UPDATE id=" + ident}};
    } catch (const LexError &error) {
        return failure(error.code);
    }
}

Result OperationEngine::erase(const Tokenized &input) {
    try {
        require_keys(input, {"id"});
        const string ident = input.pairs.at("id");
        if (!valid_id(ident)) throw LexError(Status::BadArg);
        if (registry_.get(ident) == nullptr) return {false, {"ERR NOT_FOUND"}};
        RegistrySnapshot before = registry_.snapshot();
        registry_.remove(ident);
        journal_.record("REMOVE", before);
        return {true, {"OK REMOVE id=" + ident}};
    } catch (const LexError &error) {
        return failure(error.code);
    }
}
}
