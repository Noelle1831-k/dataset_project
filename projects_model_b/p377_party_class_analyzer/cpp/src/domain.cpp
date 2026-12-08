#include "common.hpp"

namespace engine {

using namespace std;

namespace {

struct ClassRow {
    const char *name;
    const char *role;
};

const ClassRow CLASS_TABLE[] = {
    {"WARRIOR", "tank"}, {"PALADIN", "tank"}, {"PRIEST", "heal"},
    {"MAGE", "dps"},     {"ROGUE", "dps"},    {"RANGER", "dps"},
};

const char *const FIELD_NAMES[] = {"class", "atk", "def", "sup"};
const char *const ROLE_NAMES[] = {"tank", "heal", "dps"};
const int CLASS_COUNT = 6;
const int FIELD_COUNT = 4;
const int ROLE_COUNT = 3;
const int STAT_MIN = 0;
const int STAT_MAX = 100;

}  // namespace

const char *status_code(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::Syntax:
            return "SYNTAX";
        case Status::BadArg:
            return "BAD_ARG";
        case Status::BadValue:
            return "BAD_VALUE";
        case Status::Duplicate:
            return "DUPLICATE";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::TooMany:
            return "TOO_MANY";
        case Status::PartySize:
            return "PARTY_SIZE";
        case Status::JournalEmpty:
            return "JOURNAL_EMPTY";
        case Status::UnknownCommand:
            return "UNKNOWN_COMMAND";
    }
    return "BAD_ARG";
}

int Member::total() const {
    return atk + def + sup;
}

bool dom_normalize_class(const string &text, string &out) {
    string upper;
    for (char ch : text) {
        upper.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    for (int index = 0; index < CLASS_COUNT; ++index) {
        if (upper == CLASS_TABLE[index].name) {
            out = upper;
            return true;
        }
    }
    return false;
}

string dom_role_of(const string &klass) {
    for (int index = 0; index < CLASS_COUNT; ++index) {
        if (klass == CLASS_TABLE[index].name) {
            return CLASS_TABLE[index].role;
        }
    }
    return "";
}

bool dom_valid_field(const string &field) {
    for (int index = 0; index < FIELD_COUNT; ++index) {
        if (field == FIELD_NAMES[index]) {
            return true;
        }
    }
    return false;
}

bool dom_valid_role(const string &role) {
    for (int index = 0; index < ROLE_COUNT; ++index) {
        if (role == ROLE_NAMES[index]) {
            return true;
        }
    }
    return false;
}

Status dom_build_member(const string &ident, const string &klass, int atk, int guard,
                        int sup, Member &out) {
    if (!lex_valid_id(ident)) {
        return Status::BadArg;
    }
    string name;
    if (!dom_normalize_class(klass, name)) {
        return Status::BadValue;
    }
    if (atk < STAT_MIN || guard < STAT_MIN || sup < STAT_MIN) {
        return Status::BadValue;
    }
    if (atk > STAT_MAX || guard > STAT_MAX || sup > STAT_MAX) {
        return Status::BadValue;
    }
    out.ident = ident;
    out.klass = name;
    out.role = dom_role_of(name);
    out.atk = atk;
    out.def = guard;
    out.sup = sup;
    return Status::Ok;
}

Member dom_with_class(const Member &member, const string &klass) {
    Member updated = member;
    updated.klass = klass;
    updated.role = dom_role_of(klass);
    return updated;
}

Member dom_with_number(const Member &member, const string &field, int value) {
    Member updated = member;
    if (field == "atk") {
        updated.atk = value;
    } else if (field == "def") {
        updated.def = value;
    } else {
        updated.sup = value;
    }
    return updated;
}

int dom_number_field(const Member &member, const string &field) {
    if (field == "atk") {
        return member.atk;
    }
    if (field == "def") {
        return member.def;
    }
    return member.sup;
}

string dom_member_line(const Member &member) {
    string line = "MEMBER id=" + member.ident + " class=" + member.klass + " role=" +
                  member.role + " atk=" + to_string(member.atk) + " def=" +
                  to_string(member.def) + " sup=" + to_string(member.sup) +
                  " total=" + to_string(member.total());
    return line;
}

}  // namespace engine
