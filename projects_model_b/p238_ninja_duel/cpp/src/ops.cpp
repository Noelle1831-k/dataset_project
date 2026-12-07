#include "common.hpp"

namespace engine {

static const std::vector<std::string> kStyles = {"blade", "shuriken", "chain"};
static const std::vector<std::string> kMoves = {"strike", "guard", "feint", "shuriken"};

i64 compute_damage(const Ninja &actor, const Ninja &target, const std::string &move, i64 tick) {
  i64 defended = move == "shuriken" ? target.dfn / 2 : target.dfn;
  i64 raw = actor.atk * 100 / (100 + defended);
  if (style_beats(actor.style, target.style)) {
    raw = raw * 125 / 100;
  }
  if (target.guard == 1 && move != "feint") {
    raw = raw * 70 / 100;
  }
  if (tick >= kFatigueTick) {
    raw = raw * 110 / 100;
  }
  i64 factor = move == "strike" ? 100 : (move == "shuriken" ? 90 : 50);
  i64 damage = raw * factor / 100;
  return damage >= 1 ? damage : 1;
}

std::vector<std::string> Engine::register_cmd(const std::map<std::string, std::string> &pairs) {
  const std::vector<std::string> keys = {"id", "hp", "atk", "def", "spd", "style"};
  require_pairs(pairs, keys, keys);
  std::string id = decode_id(pairs.at("id"));
  i64 hp = decode_int(pairs.at("hp"), 1, 9999);
  i64 atk = decode_int(pairs.at("atk"), 1, 999);
  i64 dfn = decode_int(pairs.at("def"), 0, 999);
  i64 spd = decode_int(pairs.at("spd"), 0, 999);
  std::string style = decode_choice(pairs.at("style"), kStyles);
  if (reg_get(registry, id) != nullptr) {
    throw LexError("DUPLICATE");
  }
  if (static_cast<i64>(registry.ninjas.size()) >= kMaxNinjas) {
    throw LexError("LIMIT");
  }
  journal_push(journal, "REGISTER", registry);
  Ninja ninja;
  ninja.id = id;
  ninja.max_hp = hp;
  ninja.hp = hp;
  ninja.atk = atk;
  ninja.dfn = dfn;
  ninja.spd = spd;
  ninja.style = style;
  ninja.status = "ready";
  if (!valid_ninja(ninja)) {
    throw LexError("ARG");
  }
  reg_add(registry, ninja);
  return {"OK REGISTER id=" + id + " hp=" + std::to_string(hp) + " atk=" + std::to_string(atk) +
          " def=" + std::to_string(dfn) + " spd=" + std::to_string(spd) + " style=" + style};
}

std::vector<std::string> Engine::duel_cmd(const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, {"a", "b"}, {"a", "b"});
  Ninja *left = reg_get(registry, decode_id(pairs.at("a")));
  Ninja *right = reg_get(registry, decode_id(pairs.at("b")));
  if (left == nullptr || right == nullptr) {
    throw LexError("NOT_FOUND");
  }
  if (left->id == right->id) {
    throw LexError("ARG");
  }
  if (left->status != "ready" || right->status != "ready") {
    throw LexError("STATE");
  }
  journal_push(journal, "DUEL", registry);
  left->status = "dueling";
  right->status = "dueling";
  left->guard = 0;
  right->guard = 0;
  registry.duels.push_back(Duel{left->id, right->id, 0});
  return {"OK DUEL a=" + left->id + " b=" + right->id + " tick=0"};
}

std::vector<std::string> Engine::act_cmd(const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, {"id", "move"}, {"id", "move"});
  Ninja *actor = reg_get(registry, decode_id(pairs.at("id")));
  if (actor == nullptr) {
    throw LexError("NOT_FOUND");
  }
  std::string move = decode_choice(pairs.at("move"), kMoves);
  if (actor->status != "dueling") {
    throw LexError("STATE");
  }
  Duel *duel = reg_find_duel(registry, actor->id);
  if (duel == nullptr) {
    throw LexError("STATE");
  }
  if (move == "shuriken" && actor->style != "shuriken") {
    throw LexError("MOVE");
  }
  Ninja *target = reg_get(registry, duel->a == actor->id ? duel->b : duel->a);
  if (target == nullptr) {
    throw LexError("STATE");
  }
  journal_push(journal, "ACT", registry);
  duel->tick += 1;
  i64 tick = duel->tick;
  if (move == "guard") {
    actor->guard = 1;
    return {"OK ACT id=" + actor->id + " move=guard tick=" + std::to_string(tick) +
            " target=" + target->id};
  }
  i64 damage = compute_damage(*actor, *target, move, tick);
  actor->guard = 0;
  if (move == "feint") {
    target->guard = 0;
  }
  target->hp = std::max<i64>(0, target->hp - damage);
  std::vector<std::string> lines;
  lines.push_back("HIT id=" + actor->id + " target=" + target->id + " dmg=" +
                  std::to_string(damage) + " hp=" + std::to_string(target->hp) +
                  " tick=" + std::to_string(tick));
  if (damage >= kHeavyHit) {
    lines.push_back("ALERT heavy_hit id=" + actor->id + " target=" + target->id +
                    " dmg=" + std::to_string(damage));
  }
  if (target->hp == 0) {
    target->status = "defeated";
    actor->status = "ready";
    actor->wins += 1;
    reg_close_duel(registry, actor->id);
    lines.push_back("WINNER id=" + actor->id + " loser=" + target->id + " rounds=" +
                    std::to_string(tick));
  } else if (pct_hp(*target) <= kLowHpPct) {
    lines.push_back("ALERT low_hp id=" + target->id + " hp=" + std::to_string(target->hp) +
                    " pct=" + std::to_string(pct_hp(*target)));
  }
  return lines;
}

std::vector<std::string> Engine::rollback_cmd(const std::map<std::string, std::string> &pairs) {
  require_pairs(pairs, {"n"}, {"n"});
  i64 count = decode_int(pairs.at("n"), 1, 1000000);
  i64 depth = journal_rollback(registry, journal, count);
  return {"OK ROLLBACK n=" + std::to_string(count) + " seq=" + std::to_string(depth)};
}

}  // namespace engine
