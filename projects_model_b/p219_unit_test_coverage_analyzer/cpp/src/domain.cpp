#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::dom_coverage_bps(i64 total, i64 covered) {
    return (covered * 10000) / total;
}

Band engine::dom_band(i64 bps, i64 threshold) {
    if (bps >= threshold) {
        return Band::Pass;
    }
    if (bps >= threshold - 1000) {
        return Band::Warn;
    }
    return Band::Gap;
}

string engine::dom_band_text(Band band) {
    if (band == Band::Pass) {
        return "PASS";
    }
    if (band == Band::Warn) {
        return "WARN";
    }
    return "GAP";
}

optional<Band> engine::dom_parse_band(const string &text) {
    if (text == "PASS") {
        return Band::Pass;
    }
    if (text == "WARN") {
        return Band::Warn;
    }
    if (text == "GAP") {
        return Band::Gap;
    }
    return nullopt;
}

CoverageUnit engine::dom_build(const string &id, const string &path, i64 total,
                               i64 covered, i64 threshold) {
    if (!lex_is_ident(id)) {
        throw ProtocolError("BAD_ID");
    }
    try {
        lex_path(path);
    } catch (const ProtocolError &) {
        throw ProtocolError("SYNTAX");
    }
    if (total < 1 || total > DOM_MAX_LINES) {
        throw ProtocolError("RANGE");
    }
    if (covered < 0 || covered > total) {
        throw ProtocolError("RANGE");
    }
    if (threshold < 0 || threshold > 10000) {
        throw ProtocolError("RANGE");
    }
    const i64 bps = dom_coverage_bps(total, covered);
    return CoverageUnit{id, path, total, covered, threshold, bps, dom_band(bps, threshold)};
}

string engine::dom_line(const CoverageUnit &unit) {
    return "UNIT id=" + unit.id + " path=" + unit.path + " total=" + to_string(unit.total) +
           " covered=" + to_string(unit.covered) + " bps=" + to_string(unit.bps) +
           " threshold=" + to_string(unit.threshold) + " status=" + dom_band_text(unit.band);
}

string engine::dom_upper(string value) {
    for (char &ch : value) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return value;
}
