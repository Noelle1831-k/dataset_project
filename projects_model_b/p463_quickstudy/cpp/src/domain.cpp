#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::statusText(Status status) {
    switch (status) {
        case Status::Ok:
            return "OK";
        case Status::Syntax:
            return "SYNTAX";
        case Status::BadArg:
            return "ARG";
        case Status::BadCmd:
            return "CMD";
        case Status::Duplicate:
            return "DUP";
        case Status::NotFound:
            return "NOTFOUND";
        case Status::Empty:
            return "EMPTY";
        case Status::Full:
            return "FULL";
    }
    return "ARG";
}

bool engine::validWord(const string &text, size_t limit, bool allowPunct) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char raw : text) {
        unsigned char ch = static_cast<unsigned char>(raw);
        if (ch < 33 || ch > 126 || ch == '=') {
            return false;
        }
        if (!allowPunct && !isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::validId(const string &text) {
    return validWord(text, ID_MAX, false);
}
