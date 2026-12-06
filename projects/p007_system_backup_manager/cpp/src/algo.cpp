#include "algo.hpp"

#include <cctype>

namespace backup {

ll Snap::savings() const {
    if (logical <= stored) {
        return 0;
    }
    return logical - stored;
}

std::string Snap::label() const {
    if (kind == "full") {
        return "F";
    }
    return "I" + std::to_string(parent);
}

int Volume::ratio() const {
    return comp == 1 ? 35 : 0;
}

bool Volume::has_full() const {
    for (const Snap &s : snaps) {
        if (s.kind == "full") {
            return true;
        }
    }
    return false;
}

void Volume::totals(ll &logical, ll &stored) const {
    logical = 0;
    stored = 0;
    for (const Snap &s : snaps) {
        logical += s.logical;
        stored += s.stored;
    }
}

ll Volume::savings() const {
    ll logical = 0;
    ll stored = 0;
    totals(logical, stored);
    return logical - stored;
}

bool parse_uint(const std::string &text, ll &result) {
    size_t start = 0;
    if (!text.empty() && text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    ll value = 0;
    for (size_t i = start; i < text.size(); i++) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<ll>(ch - '0');
        if (value > 9000000000000000000LL) {
            return false;
        }
    }
    result = value;
    return true;
}

ll stored_bytes(ll logical, int ratio) {
    return (logical * (100 - ratio)) / 100;
}

ll compression_gain(ll size, int ratio) {
    return size - stored_bytes(size, ratio);
}

bool restore_cost(const std::vector<Snap> &snaps, ll sid, ll &cost) {
    if (sid < 1 || sid > static_cast<ll>(snaps.size())) {
        return false;
    }
    size_t idx = static_cast<size_t>(sid - 1);
    cost = snaps[idx].logical;
    long long cursor = static_cast<long long>(idx) - 1;
    while (cursor >= 0) {
        const Snap &prev = snaps[static_cast<size_t>(cursor)];
        if (prev.kind != "incr") {
            break;
        }
        cost += prev.stored;
        cursor -= 1;
    }
    return true;
}

ll checksum(ll cost, ll logical) {
    return (cost * 31 + logical) % MOD_CHECKSUM;
}

int limit_clamp(ll limit, ll &cap) {
    if (limit < 1) {
        return -1;
    }
    cap = limit > 50 ? 50 : limit;
    return 0;
}

const Volume *rank_best(const std::vector<const Volume *> &volumes) {
    const Volume *best = nullptr;
    ll best_val = 0;
    for (const Volume *v : volumes) {
        ll val = v->savings();
        if (best == nullptr) {
            best = v;
            best_val = val;
            continue;
        }
        if (val > best_val) {
            best = v;
            best_val = val;
        } else if (val == best_val && v->num < best->num) {
            best = v;
        }
    }
    return best;
}

std::string join_tokens(const std::vector<std::string> &tokens) {
    std::string out;
    for (size_t i = 0; i < tokens.size(); i++) {
        if (i > 0) {
            out.push_back('\n');
        }
        out += tokens[i];
    }
    return out;
}

void split_tokens(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r')) {
            i++;
        }
        if (i >= line.size()) {
            break;
        }
        size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            i++;
        }
        tokens.push_back(line.substr(start, i - start));
    }
}

} // namespace backup
