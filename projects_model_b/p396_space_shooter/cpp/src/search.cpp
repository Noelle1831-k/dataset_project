#include "common.hpp"

namespace engine {
namespace {
i64 class_rank(const std::string& kind) {
    if (kind == "boss") return 3;
    if (kind == "fighter") return 2;
    return 1;
}
}  // namespace

std::vector<Enemy> selected_enemies(const Registry& reg, const std::string& kind,
                                    const std::string& status, i64 minhp, bool use_kind,
                                    bool use_status) {
    std::vector<Enemy> rows;
    for (const Enemy& enemy : reg.ordered()) {
        if (use_kind && enemy.kind != kind) continue;
        if (use_status && enemy.status != status) continue;
        if (enemy.hp < minhp) continue;
        rows.push_back(enemy);
    }
    return rows;
}

std::vector<std::string> render_enemies(const Registry& reg,
                                        const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"mode"}, {"type", "status", "minhp"});
    if (!bad.empty()) return {"ERR " + bad};
    const auto kind_it = fields.find("type");
    const auto status_it = fields.find("status");
    if (kind_it != fields.end() && !valid_kind(kind_it->second)) return {"ERR TYPE"};
    if (status_it != fields.end() && !valid_status(status_it->second)) return {"ERR TYPE"};
    i64 minhp = 0;
    const auto hp_it = fields.find("minhp");
    if (hp_it != fields.end()) {
        if (!decode_int(hp_it->second, minhp)) return {"ERR TYPE"};
        if (minhp < 0 || minhp > 500) return {"ERR RANGE"};
    }
    const std::string kind = kind_it == fields.end() ? "" : kind_it->second;
    const std::string status = status_it == fields.end() ? "" : status_it->second;
    std::vector<std::string> lines;
    for (const Enemy& enemy : selected_enemies(reg, kind, status, minhp,
                                               kind_it != fields.end(),
                                               status_it != fields.end())) {
        lines.push_back("ENEMY id=" + enemy.ident + " type=" + enemy.kind +
                        " x=" + std::to_string(enemy.x) + " y=" + std::to_string(enemy.y) +
                        " hp=" + std::to_string(enemy.hp) +
                        " maxhp=" + std::to_string(enemy.max_hp) +
                        " status=" + enemy.status);
    }
    return lines;
}

std::vector<std::string> render_top(const Registry& reg,
                                    const std::map<std::string, std::string>& fields) {
    const std::string bad = require_keys(fields, {"mode", "k"});
    if (!bad.empty()) return {"ERR " + bad};
    i64 k = 0;
    if (!decode_int(fields.at("k"), k)) return {"ERR TYPE"};
    if (k < 1 || k > 10) return {"ERR RANGE"};
    std::vector<Enemy> rows = reg.active_enemies();
    std::sort(rows.begin(), rows.end(), [](const Enemy& left, const Enemy& right) {
        if (left.hp != right.hp) return left.hp > right.hp;
        if (class_rank(left.kind) != class_rank(right.kind)) {
            return class_rank(left.kind) > class_rank(right.kind);
        }
        return left.ident < right.ident;
    });
    std::vector<std::string> lines;
    for (std::size_t index = 0; index < rows.size() && index < static_cast<std::size_t>(k); ++index) {
        lines.push_back("TOP rank=" + std::to_string(index + 1) + " id=" + rows[index].ident +
                        " type=" + rows[index].kind + " hp=" + std::to_string(rows[index].hp));
    }
    return lines;
}
}  // namespace engine
