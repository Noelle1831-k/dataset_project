#include "common.hpp"
#include <climits>

using namespace std;
using namespace engine;

namespace engine {

bool Entry::blocked() const {
    return risk >= 700;
}

Entry Entry::clone() const {
    return Entry{ident, port, proto, peer, tier, risk, active};
}

namespace dom {

static const char *kProtocols[] = {"TCP", "UDP"};
static const char *kTiers[] = {"TRUSTED", "GUEST", "UNKNOWN"};

bool valid_ident(const string &token) {
    if (token.empty() || token.size() > 32) return false;
    for (unsigned char ch : token) {
        if (ch < 0x21 || ch > 0x7e) return false;
    }
    return true;
}

bool valid_proto(const string &token) {
    return token == kProtocols[0] || token == kProtocols[1];
}

bool valid_tier(const string &token) {
    for (const char *tier : kTiers) {
        if (token == tier) return true;
    }
    return false;
}

bool valid_field(const string &token) {
    return token == "PORT" || token == "PROTO" || token == "PEER"
        || token == "TIER" || token == "RISK";
}

bool make_entry(const string &ident, i64 port, const string &proto,
                const string &peer, const string &tier, i64 risk, Entry &out) {
    if (!valid_ident(ident) || !valid_proto(proto) || !valid_tier(tier)) return false;
    if (peer.empty() || peer.size() > 64) return false;
    out = Entry{ident, port, proto, peer, tier, risk, true};
    return true;
}

bool update_entry(Entry &entry, const string &field, const string &raw) {
    if (!valid_field(field)) return false;
    if (field == "PEER") {
        if (raw.empty() || raw.size() > 64) return false;
        entry.peer = raw;
        return true;
    }
    if (field == "PROTO" || field == "TIER") {
        string value = lex::normalize(raw);
        if (field == "PROTO" && !valid_proto(value)) return false;
        if (field == "TIER" && !valid_tier(value)) return false;
        if (field == "PROTO") entry.proto = value;
        else entry.tier = value;
        return true;
    }
    i64 value = 0;
    i64 high = field == "PORT" ? 65535 : 1000;
    if (!lex::parse_int(raw, 0, high, value)) return false;
    if (field == "PORT") entry.port = value;
    else entry.risk = value;
    return true;
}

}
}
