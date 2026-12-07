#include "common.hpp"

using namespace std;

namespace engine {

string error_line(Status code) {
    switch (code) {
        case Status::BadArg: return "ERR ARG";
        case Status::NotFound: return "ERR NOTFOUND";
        case Status::Empty: return "ERR EMPTY";
        case Status::Syntax: return "ERR SYNTAX";
        case Status::Bounds: return "ERR BOUNDS";
        case Status::Duplicate: return "ERR DUP";
        case Status::NoChange: return "ERR NOCHANGE";
        case Status::Quarantine: return "ERR QUARANTINE";
        case Status::Journal: return "ERR JOURNAL";
        case Status::Limit: return "ERR LIMIT";
        case Status::Unknown: return "ERR UNKNOWN";
        default: return "OK";
    }
}

string fingerprint(const string &path, i64 size_kb) {
    i64 seed = 0x5AFE;
    for (char ch : path) {
        seed = (seed * 131 + static_cast<i64>(ch)) % 0xFFFFFF;
    }
    seed = (seed * 257 + size_kb) % 0xFFFFFF;
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%06llx", static_cast<unsigned long long>(seed));
    return string(buffer);
}

string base_status(i64 risk) {
    if (risk <= CLEAN_MAX) {
        return STATUS_CLEAN;
    }
    if (risk <= SUSPECT_MAX) {
        return STATUS_SUSPECT;
    }
    return STATUS_INFECTED;
}

string status_of(const Record &rec) {
    if (rec.quarantine != 0) {
        return STATUS_QUARANTINED;
    }
    return base_status(rec.risk);
}

bool drifted(const Record &rec) {
    return rec.digest != fingerprint(rec.path, rec.size_kb);
}

int seal_flag(const Record &rec) {
    return drifted(rec) ? 1 : 0;
}

Record make_record(const string &id, const string &path, i64 size_kb, i64 risk) {
    Record rec;
    rec.id = id;
    rec.path = path;
    rec.size_kb = size_kb;
    rec.risk = risk;
    rec.quarantine = 0;
    rec.digest = fingerprint(path, size_kb);
    return rec;
}

}
