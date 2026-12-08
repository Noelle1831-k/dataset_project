#include "common.hpp"

namespace engine {
namespace {

OpResult failure(const std::string &code) {
    OpResult result;
    result.error = code;
    return result;
}

OpResult success(const std::string &command, const Finding &finding) {
    OpResult result;
    result.ok = true;
    result.command = command;
    result.finding = finding;
    return result;
}

std::string apply_field(Finding &finding, const std::string &key,
                        const std::string &value) {
    if (key == "asset") {
        if (!is_alnum_token(value, 16)) {
            return "ASSET";
        }
        finding.asset = value;
        return "";
    }
    if (key == "category") {
        if (!valid_category(value)) {
            return "CATEGORY";
        }
        finding.category = value;
        return "";
    }
    if (key == "status") {
        if (!valid_status(value)) {
            return "STATUS";
        }
        finding.status = value;
        return "";
    }
    const auto parsed = parse_int(value);
    if (key == "severity") {
        if (!parsed || *parsed < 1 || *parsed > 5) {
            return "SEVERITY";
        }
        finding.severity = *parsed;
        return "";
    }
    if (!parsed || *parsed < 0 || *parsed > 10000) {
        return "CONFIDENCE";
    }
    finding.confidence = *parsed;
    return "";
}

}  // namespace

OpResult Operations::reg(const std::vector<std::string> &parts) {
    if (parts.size() != 6) {
        return failure("SYNTAX");
    }
    const std::string &ident = parts[1];
    const std::string &asset = parts[2];
    const std::string &category = parts[3];
    if (!is_alnum_token(ident, 12)) {
        return failure("ID");
    }
    if (!is_alnum_token(asset, 16)) {
        return failure("ASSET");
    }
    if (!valid_category(category)) {
        return failure("CATEGORY");
    }
    const auto severity = parse_int(parts[4]);
    if (!severity || *severity < 1 || *severity > 5) {
        return failure("SEVERITY");
    }
    const auto confidence = parse_int(parts[5]);
    if (!confidence || *confidence < 0 || *confidence > 10000) {
        return failure("CONFIDENCE");
    }
    if (registry_.get(ident) != nullptr) {
        return failure("DUP");
    }
    const Finding finding = build_finding(ident, asset, category, *severity,
                                           *confidence);
    journal_.record(registry_);
    registry_.add(finding);
    return success("REGISTER", finding);
}

OpResult Operations::update(const std::vector<std::string> &parts) {
    if (parts.size() < 3) {
        return failure("SYNTAX");
    }
    const Finding *current = registry_.get(parts[1]);
    if (current == nullptr) {
        return failure("NOTFOUND");
    }
    std::vector<std::pair<std::string, std::string>> changes;
    for (std::size_t i = 2; i < parts.size(); ++i) {
        const auto pair = parse_assignment(parts[i]);
        if (!pair) {
            return failure("ARG");
        }
        const std::string &key = pair->first;
        if (key != "asset" && key != "category" && key != "severity" &&
            key != "confidence" && key != "status") {
            return failure("FIELD");
        }
        bool replaced = false;
        for (auto &change : changes) {
            if (change.first == key) {
                change.second = pair->second;
                replaced = true;
                break;
            }
        }
        if (!replaced) {
            changes.push_back(*pair);
        }
    }
    Finding updated = *current;
    for (const auto &change : changes) {
        const std::string error = apply_field(updated, change.first,
                                              change.second);
        if (!error.empty()) {
            return failure(error);
        }
    }
    if (!valid_transition(current->status, updated.status)) {
        return failure("TRANSITION");
    }
    updated.score = compute_score(updated.severity, updated.confidence);
    updated.alert = alert_active(updated.severity, updated.confidence);
    journal_.record(registry_);
    registry_.replace(updated, current->alert);
    return success("UPDATE", updated);
}

OpResult Operations::remove(const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return failure("SYNTAX");
    }
    const Finding *finding = registry_.get(parts[1]);
    if (finding == nullptr) {
        return failure("NOTFOUND");
    }
    if (finding->status != STATUS_RESOLVED &&
        finding->status != STATUS_SUPPRESSED) {
        return failure("STATE");
    }
    const Finding saved = *finding;
    journal_.record(registry_);
    registry_.remove(parts[1]);
    return success("REMOVE", saved);
}

OpResult Operations::rollback(const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return failure("SYNTAX");
    }
    const auto steps = parse_int(parts[1]);
    if (!steps || *steps < 0) {
        return failure("ARG");
    }
    if (static_cast<std::size_t>(*steps) > journal_.size()) {
        return failure("RANGE");
    }
    journal_.rollback(registry_, *steps);
    OpResult result;
    result.ok = true;
    result.command = "ROLLBACK";
    result.steps = *steps;
    return result;
}

Registry &Operations::registry() {
    return registry_;
}

const Registry &Operations::registry() const {
    return registry_;
}

JournalLog &Operations::journal() {
    return journal_;
}

}  // namespace engine
