#include "common.h"

const char *dom_error(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOTFOUND";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BOUNDS: return "ERR BOUNDS";
        case ST_DUP: return "ERR DUP";
        case ST_NOCHANGE: return "ERR NOCHANGE";
        case ST_QUARANTINE: return "ERR QUARANTINE";
        case ST_JOURNAL: return "ERR JOURNAL";
        case ST_LIMIT: return "ERR LIMIT";
        case ST_UNKNOWN: return "ERR UNKNOWN";
        default: return "OK";
    }
}

void dom_fingerprint(const char *path, int64_t size_kb, char *out) {
    uint64_t seed = 0x5AFE;
    for (size_t index = 0; path[index] != '\0'; index += 1) {
        seed = (seed * 131u + (uint64_t)(unsigned char)path[index]) % 0xFFFFFFu;
    }
    seed = (seed * 257u + (uint64_t)size_kb) % 0xFFFFFFu;
    snprintf(out, SC_DIGEST_MAX, "%06x", (unsigned int)seed);
}

const char *dom_base_status(int64_t risk) {
    if (risk <= SC_CLEAN_MAX) {
        return "CLEAN";
    }
    if (risk <= SC_SUSPECT_MAX) {
        return "SUSPECT";
    }
    return "INFECTED";
}

const char *dom_status(const DomRecord *rec) {
    if (rec->quarantine != 0) {
        return "QUARANTINED";
    }
    return dom_base_status(rec->risk);
}

int dom_drifted(const DomRecord *rec) {
    char expected[SC_DIGEST_MAX];
    dom_fingerprint(rec->path, rec->size_kb, expected);
    return strcmp(expected, rec->digest) == 0 ? 0 : 1;
}

int dom_seal(const DomRecord *rec) {
    return dom_drifted(rec);
}

void dom_create(DomRecord *rec, const char *id, const char *path, int64_t size_kb, int64_t risk) {
    strcpy(rec->id, id);
    strcpy(rec->path, path);
    rec->size_kb = size_kb;
    rec->risk = risk;
    rec->quarantine = 0;
    dom_fingerprint(path, size_kb, rec->digest);
}
