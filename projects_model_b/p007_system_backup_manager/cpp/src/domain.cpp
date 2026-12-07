#include "common.hpp"

namespace engine {

std::string normalize_mode(const std::string &value) {
    std::string mode = value;
    for (char &c : mode) {
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
    }
    if (mode != "FULL" && mode != "INCR") {
        throw CliError("BAD_MODE");
    }
    return mode;
}

i64 default_ratio(const std::string &mode) {
    return mode == "FULL" ? 9000 : 3000;
}

Archive build_archive(const std::string &ident, const std::string &target,
                      const std::string &mode, i64 size, bool has_ratio,
                      i64 ratio) {
    if (!valid_id(ident)) {
        throw CliError("BAD_ID");
    }
    if (!valid_target(target)) {
        throw CliError("BAD_TARGET");
    }
    std::string normalized = normalize_mode(mode);
    if (size < 0 || size > SIZE_MAX_MB) {
        throw CliError("RANGE");
    }
    i64 effective_ratio = has_ratio ? ratio : default_ratio(normalized);
    if (effective_ratio < 0 || effective_ratio > RATIO_MAX_BP) {
        throw CliError("RANGE");
    }
    Archive archive;
    archive.ident = ident;
    archive.target = target;
    archive.mode = normalized;
    archive.size = size;
    archive.ratio = effective_ratio;
    return archive;
}

i64 effective_mb(const Archive &archive) {
    return (archive.size * archive.ratio) / 10000;
}

i64 restore_cost(const Archive &archive) {
    return (effective_mb(archive) * 3) / 2 + 7;
}

std::string restore_status(i64 cost, bool has_budget, i64 budget, i64 &remaining) {
    if (!has_budget || budget >= cost) {
        remaining = 0;
        return "FULL";
    }
    if (budget <= 0) {
        remaining = cost;
        return "BLOCKED";
    }
    remaining = cost - budget;
    return "PARTIAL";
}

}  // namespace engine
