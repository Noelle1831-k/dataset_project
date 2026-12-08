#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

void require_domain(const Args &args, initializer_list<const char *> required,
                    initializer_list<const char *> optional = {}) {
    try {
        lex_require(args, required, optional);
    } catch (const LexFailure &) {
        throw EngineFailure{Status::BadArg, ""};
    }
}

string decode_id(const Args &args) {
    try {
        return lex_identifier(args.at("id"));
    } catch (const LexFailure &) {
        throw EngineFailure{Status::BadArg, ""};
    }
}

Character &require_character(Registry *registry, const string &id) {
    Character *character = registry->find(id);
    if (character == nullptr) throw EngineFailure{Status::NotFound, "id=" + id};
    return *character;
}

} // namespace

vector<string> Engine::create(const Args &args) {
    require_domain(args, {"id", "name", "race", "class"});
    string id;
    string name;
    string race;
    string klass;
    try {
        id = lex_identifier(args.at("id"));
        name = lex_identifier(args.at("name"));
        race = lex_enum(args.at("race"), {"HUMAN", "ELF", "DWARF", "ORC"});
        klass = lex_enum(args.at("class"), {"WARRIOR", "MAGE", "ROGUE", "CLERIC"});
    } catch (const LexFailure &) {
        throw EngineFailure{Status::BadArg, ""};
    }
    Character character = dom_build(id, name, race, klass);
    if (!registry->add(character)) throw EngineFailure{Status::Exists, "id=" + id};
    journal->record("CREATE");
    ostringstream out;
    out << "OK CREATE id=" << id << " level=1 xp=0 points=3 score=" << character.score();
    return {out.str()};
}

vector<string> Engine::train(const Args &args) {
    require_domain(args, {"id"}, {"xp", "stat", "points"});
    string id = decode_id(args);
    Character &character = require_character(registry, id);
    if (args.count("xp") && !args.count("stat") && !args.count("points")) {
        i64 gain;
        try {
            gain = lex_int(args.at("xp"), 1, 5000);
        } catch (const LexFailure &) {
            throw EngineFailure{Status::BadArg, ""};
        }
        dom_apply_experience(character, gain);
        journal->record("TRAIN_XP");
        ostringstream out;
        out << "OK TRAIN id=" << id << " xp_gain=" << gain << " level=" << character.level
            << " xp=" << character.xp << " points=" << character.points;
        return {out.str()};
    }
    if (args.count("stat") && args.count("points") && !args.count("xp")) {
        string stat;
        i64 amount;
        try {
            stat = lex_enum(args.at("stat"), {"STR", "AGI", "INT", "VIT"});
            amount = lex_int(args.at("points"), 1, 999);
        } catch (const LexFailure &) {
            throw EngineFailure{Status::BadArg, ""};
        }
        if (amount > character.points) {
            throw EngineFailure{Status::Policy, "points=" + to_string(character.points)};
        }
        character.points -= amount;
        character.stats[stat] += amount;
        journal->record("TRAIN_STAT");
        ostringstream out;
        out << "OK TRAIN id=" << id << " stat=" << stat << " gain=" << amount
            << " level=" << character.level << " xp=" << character.xp
            << " points=" << character.points;
        return {out.str()};
    }
    throw EngineFailure{Status::BadArg, ""};
}

vector<string> Engine::equip(const Args &args) {
    require_domain(args, {"id", "slot", "item"});
    string id = decode_id(args);
    Character &character = require_character(registry, id);
    string slot;
    string item;
    try {
        slot = lex_enum(args.at("slot"), {"WEAPON", "ARMOR", "TRINKET"});
        item = args.at("item");
        for (char &ch : item) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    } catch (const LexFailure &) {
        throw EngineFailure{Status::BadArg, ""};
    }
    string itemSlot;
    string stat;
    i64 amount;
    if (item != "NONE" && !dom_item(item, itemSlot, stat, amount)) {
        throw EngineFailure{Status::BadArg, ""};
    }
    if (item != "NONE" && itemSlot != slot) throw EngineFailure{Status::BadArg, ""};
    string old = character.equipment[slot];
    if (old != "NONE") {
        string oldSlot;
        string oldStat;
        i64 oldAmount;
        dom_item(old, oldSlot, oldStat, oldAmount);
        character.stats[oldStat] -= oldAmount;
    }
    if (item != "NONE") character.stats[stat] += amount;
    character.equipment[slot] = item;
    journal->record("EQUIP");
    ostringstream out;
    out << "OK EQUIP id=" << id << " slot=" << slot << " item=" << item
        << " bonus=" << (item == "NONE" ? 0 : amount);
    return {out.str()};
}

vector<string> Engine::remove(const Args &args) {
    require_domain(args, {"id"});
    string id = decode_id(args);
    if (!registry->remove(id)) throw EngineFailure{Status::NotFound, "id=" + id};
    journal->record("REMOVE");
    return {"OK REMOVE id=" + id};
}

vector<string> Engine::rollback(const Args &args) {
    require_domain(args, {"n"});
    i64 steps;
    try {
        steps = lex_int(args.at("n"), 1, 10000);
    } catch (const LexFailure &) {
        throw EngineFailure{Status::BadArg, ""};
    }
    if (journal->available() == 0) throw EngineFailure{Status::Empty, "history=0"};
    size_t remaining = 0;
    if (!journal->rollback(steps, remaining)) {
        throw EngineFailure{Status::BadArg,
            "history=" + to_string(journal->available())};
    }
    return {"OK ROLLBACK n=" + to_string(steps) + " remaining=" + to_string(remaining)};
}

vector<string> Engine::inspect(const Args &args) {
    require_domain(args, {"id"});
    string id = decode_id(args);
    Character &character = require_character(registry, id);
    ostringstream out;
    out << "CHAR id=" << id << " name=" << character.name << " race=" << character.race
        << " class=" << character.klass << " level=" << character.level
        << " xp=" << character.xp << " points=" << character.points;
    for (const char *stat : STAT_NAMES) {
        out << " " << stat << "=" << character.stats[stat];
    }
    for (const char *slot : SLOT_NAMES) {
        out << " " << slot << "=" << character.equipment[slot];
    }
    out << " score=" << character.score();
    return {out.str()};
}

} // namespace engine
