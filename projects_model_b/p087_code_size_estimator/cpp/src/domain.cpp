#include "common.hpp"

using namespace std;
using namespace engine;

i64 Module::total() const {
    return loc + comments + blanks;
}

i64 Module::density() const {
    const i64 all = total();
    return all <= 0 ? 0 : (loc * 10000) / all;
}

SizeClass Module::size() const {
    if (loc == 0) {
        return SizeClass::Empty;
    }
    if (loc <= 500) {
        return SizeClass::Small;
    }
    if (loc <= 2000) {
        return SizeClass::Medium;
    }
    return SizeClass::Large;
}

const vector<string> &engine::languages() {
    static const vector<string> values = {"C", "CPP", "PY", "JS", "GO",
                                          "RS", "JAVA", "TS", "OTHER"};
    return values;
}

bool engine::normalizeLang(const string &raw, string &lang) {
    string upper = raw;
    for (char &ch : upper) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (const string &candidate : languages()) {
        if (candidate == upper) {
            lang = upper;
            return true;
        }
    }
    return false;
}

const char *engine::sizeName(SizeClass status) {
    switch (status) {
    case SizeClass::Empty:
        return "EMPTY";
    case SizeClass::Small:
        return "SMALL";
    case SizeClass::Medium:
        return "MEDIUM";
    case SizeClass::Large:
        return "LARGE";
    }
    return "EMPTY";
}

bool engine::makeModule(const string &id, const string &lang, i64 loc,
                        i64 comments, i64 blanks, i64 deps, Module &module) {
    if (!validId(id)) {
        return false;
    }
    string normalized;
    if (!normalizeLang(lang, normalized)) {
        return false;
    }
    if (loc < 0 || comments < 0 || blanks < 0 || deps < 0 ||
        loc > MAX_FIELD || comments > MAX_FIELD || blanks > MAX_FIELD ||
        deps > MAX_FIELD) {
        return false;
    }
    module.id = id;
    module.lang = normalized;
    module.loc = loc;
    module.comments = comments;
    module.blanks = blanks;
    module.deps = deps;
    return true;
}
