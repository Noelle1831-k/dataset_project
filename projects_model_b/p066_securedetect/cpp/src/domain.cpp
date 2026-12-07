#include "common.hpp"
using namespace std;
using namespace engine;

i64 Threat::score() const {
    return severity * 2000 + confidence / 2;
}

bool Threat::alert() const {
    return score() >= ALERT_THRESHOLD;
}

Threat engine::build_threat(const Args& args) {
    Threat threat;
    threat.ident = parse_identifier(args.at("id"));
    threat.category = upper_copy(parse_word(args.at("category")));
    threat.severity = parse_integer(args.at("severity"), MIN_SEVERITY, MAX_SEVERITY);
    threat.confidence = parse_integer(args.at("confidence"), MIN_CONFIDENCE, MAX_CONFIDENCE);
    threat.source = lower_copy(parse_word(args.at("source")));
    const string requested = contains_key(args, "status") ? args.at("status") : "OPEN";
    threat.status = parse_status(requested);
    return threat;
}

Threat engine::with_update(const Threat& threat, const string& field, const string& value) {
    Threat updated = threat;
    if (field == "category") {
        updated.category = upper_copy(parse_word(value));
    } else if (field == "source") {
        updated.source = lower_copy(parse_word(value));
    } else if (field == "status") {
        updated.status = parse_status(value);
    } else if (field == "severity") {
        updated.severity = parse_integer(value, MIN_SEVERITY, MAX_SEVERITY);
    } else if (field == "confidence") {
        updated.confidence = parse_integer(value, MIN_CONFIDENCE, MAX_CONFIDENCE);
    } else {
        throw ProtocolError{"VALUE"};
    }
    return updated;
}

string engine::canonical_row(const Threat& threat) {
    ostringstream output;
    output << "id=" << threat.ident << " category=" << threat.category
           << " severity=" << threat.severity << " confidence=" << threat.confidence
           << " source=" << threat.source << " status=" << threat.status
           << " score=" << threat.score() << " alert=" << (threat.alert() ? 1 : 0);
    return output.str();
}
