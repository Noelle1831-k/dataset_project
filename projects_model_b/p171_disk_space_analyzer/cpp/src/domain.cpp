#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::dom_build(const string &path, i64 size, const string &kind, Entry &out) {
    if (!lex_path(path)) {
        return false;
    }
    if (size < 0 || size > MAX_SIZE) {
        return false;
    }
    if (kind != "FILE" && kind != "DIR") {
        return false;
    }
    out.path = path;
    out.size = size;
    out.kind = kind;
    return true;
}

bool engine::dom_alert(const Entry &entry) {
    return entry.size >= ALERT_BYTES;
}
