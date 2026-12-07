#include "common.hpp"

namespace engine {

std::string OperationEngine::handle_register(const Args &args) {
    check_keys(args, {"id", "target", "mode", "size", "ratio"});
    std::string ident = require_arg(args, "id");
    std::string target = require_arg(args, "target");
    std::string mode = require_arg(args, "mode");
    i64 size = decode_bounded(require_arg(args, "size"), 0, SIZE_MAX_MB);
    bool has_ratio = has_key(args, "ratio");
    i64 ratio = has_ratio ? decode_bounded(args.at("ratio"), 0, RATIO_MAX_BP) : 0;
    Archive archive = build_archive(ident, target, mode, size, has_ratio, ratio);
    if (registry->has(archive.ident)) {
        throw CliError("DUP_ID");
    }
    journal->push("REGISTER", registry->snapshot());
    registry->add(archive);
    std::ostringstream out;
    out << "OK REGISTER " << archive.ident << " " << archive.size
        << " " << archive.ratio;
    return out.str();
}

std::string OperationEngine::handle_update(const Args &args) {
    check_keys(args, {"id", "target", "mode", "size", "ratio"});
    std::string ident = require_arg(args, "id");
    bool has_field = has_key(args, "target") || has_key(args, "mode") ||
                     has_key(args, "size") || has_key(args, "ratio");
    if (!has_field) {
        throw CliError("NO_FIELDS");
    }
    const Archive *existing = registry->find(ident);
    if (existing == nullptr) {
        throw CliError("NOT_FOUND");
    }
    Archive current = *existing;
    std::string target = has_key(args, "target") ? args.at("target") : current.target;
    std::string mode = has_key(args, "mode") ? args.at("mode") : current.mode;
    i64 size = has_key(args, "size")
        ? decode_bounded(args.at("size"), 0, SIZE_MAX_MB) : current.size;
    bool has_ratio = has_key(args, "ratio");
    i64 ratio = has_ratio ? decode_bounded(args.at("ratio"), 0, RATIO_MAX_BP) : 0;
    std::string normalized = normalize_mode(mode);
    if (!has_ratio && has_key(args, "mode") && normalized != current.mode) {
        ratio = default_ratio(normalized);
        has_ratio = true;
    } else if (!has_ratio) {
        ratio = current.ratio;
    }
    Archive updated = build_archive(ident, target, normalized, size, true, ratio);
    journal->push("UPDATE", registry->snapshot());
    registry->add(updated);
    std::ostringstream out;
    out << "OK UPDATE " << ident << " " << updated.size << " " << updated.ratio;
    return out.str();
}

std::string OperationEngine::handle_remove(const Args &args) {
    check_keys(args, {"id"});
    std::string ident = require_arg(args, "id");
    const Archive *found = registry->find(ident);
    if (found == nullptr) {
        throw CliError("NOT_FOUND");
    }
    Archive saved = *found;
    journal->push("REMOVE", registry->snapshot());
    registry->remove(ident);
    std::ostringstream out;
    out << "OK REMOVE " << ident << " " << saved.size;
    return out.str();
}

std::string OperationEngine::handle_restore(const Args &args) {
    check_keys(args, {"id", "budget"});
    std::string ident = require_arg(args, "id");
    const Archive *found = registry->find(ident);
    if (found == nullptr) {
        throw CliError("NOT_FOUND");
    }
    bool has_budget = has_key(args, "budget");
    i64 budget = has_budget ? decode_bounded(args.at("budget"), 0, BUDGET_MAX) : 0;
    i64 cost = restore_cost(*found);
    i64 remaining = 0;
    std::string status = restore_status(cost, has_budget, budget, remaining);
    std::ostringstream out;
    out << "OK RESTORE " << ident << " " << status << " " << cost
        << " " << remaining;
    return out.str();
}

std::string OperationEngine::handle_rollback(const Args &args) {
    check_keys(args, {"steps"});
    i64 steps = decode_bounded(require_arg(args, "steps"), 1, 1000);
    i64 depth = journal->rollback(*registry, steps);
    std::ostringstream out;
    out << "OK ROLLBACK " << steps << " " << depth;
    return out.str();
}

}  // namespace engine
