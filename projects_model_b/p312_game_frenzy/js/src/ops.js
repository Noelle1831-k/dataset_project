"use strict";

// Stateful domain operations and transactional policy checks.
const { GEAR_NAMES, applyGear, createPlayer, isAlive, strikeDamage } =
  require("./domain");
const { checkKeys, parseInteger, validId } = require("./lexer");

function createOperations(registry, journal) {
  function frame() {
    journal.push(registry.snapshot());
  }

  function init(args) {
    const error = checkKeys(args, [], []);
    if (error) {
      return { ok: false, error };
    }
    registry.reset();
    journal.clear();
    return { ok: true, lines: ["OK INIT"] };
  }

  function register(args) {
    let error = checkKeys(args, ["id", "role"], ["id", "role"]);
    if (error) {
      return { ok: false, error };
    }
    const pid = args.id;
    if (!validId(pid)) {
      return { ok: false, error: "BAD_ID" };
    }
    const role = args.role.toUpperCase();
    const built = createPlayer(pid, role);
    if (built.error) {
      return { ok: false, error: built.error };
    }
    if (registry.find(pid)) {
      return { ok: false, error: "DUP_ID" };
    }
    frame();
    registry.add(built.player);
    const player = built.player;
    return { ok: true, lines: ["OK REGISTER id=" + pid + " role=" + role
      + " hp=" + player.hp + " atk=" + player.atk + " def=" + player.def] };
  }

  function equip(args) {
    let error = checkKeys(args, ["id", "item"], ["id", "item"]);
    if (error) {
      return { ok: false, error };
    }
    const pid = args.id;
    if (!validId(pid)) {
      return { ok: false, error: "BAD_ID" };
    }
    const player = registry.find(pid);
    if (!player) {
      return { ok: false, error: "NO_PLAYER" };
    }
    const item = args.item.toUpperCase();
    if (!GEAR_NAMES.includes(item)) {
      return { ok: false, error: "UNKNOWN_ITEM" };
    }
    frame();
    applyGear(player, item);
    return { ok: true, lines: ["OK EQUIP id=" + pid + " item=" + item
      + " atk=" + player.atk + " def=" + player.def + " hp=" + player.hp
      + " max=" + player.maxHp] };
  }

  function strike(args) {
    let error = checkKeys(args, ["attacker", "target"],
      ["attacker", "target"]);
    if (error) {
      return { ok: false, error };
    }
    const attackerId = args.attacker;
    const targetId = args.target;
    if (!validId(attackerId) || !validId(targetId)) {
      return { ok: false, error: "BAD_ID" };
    }
    if (attackerId === targetId) {
      return { ok: false, error: "SELF_TARGET" };
    }
    const attacker = registry.find(attackerId);
    if (!attacker) {
      return { ok: false, error: "NO_ACTOR" };
    }
    const target = registry.find(targetId);
    if (!target) {
      return { ok: false, error: "NO_TARGET" };
    }
    if (!isAlive(attacker) || !isAlive(target)) {
      return { ok: false, error: "KO" };
    }
    frame();
    const damage = strikeDamage(attacker, target);
    target.hp -= damage;
    if (target.hp < 0) {
      target.hp = 0;
    }
    attacker.score += damage;
    let knockout = 0;
    if (!isAlive(target)) {
      knockout = 1;
      attacker.score += 100;
      attacker.kos += 1;
      attacker.wins += 1;
      target.losses += 1;
    }
    registry.advance(1);
    return { ok: true, lines: ["OK STRIKE tick=" + registry.getTick()
      + " atk=" + attackerId + " tgt=" + targetId + " dmg=" + damage
      + " hp=" + target.hp + " ko=" + knockout
      + " score=" + attacker.score] };
  }

  function step(args) {
    let error = checkKeys(args, ["n"], ["n"]);
    if (error) {
      return { ok: false, error };
    }
    const parsed = parseInteger(args.n, 1, 50);
    if (parsed.error) {
      return { ok: false, error: parsed.error };
    }
    frame();
    registry.advance(parsed.value);
    let healed = 0;
    for (const player of registry.ordered()) {
      if (!isAlive(player)) {
        continue;
      }
      const oldHp = player.hp;
      player.hp = Math.min(player.maxHp, player.hp + parsed.value * 2);
      healed += player.hp - oldHp;
    }
    return { ok: true, lines: ["OK STEP n=" + parsed.value + " tick="
      + registry.getTick() + " healed=" + healed + " alive="
      + registry.aliveCount()] };
  }

  function rollback(args) {
    let error = checkKeys(args, ["n"], ["n"]);
    if (error) {
      return { ok: false, error };
    }
    const parsed = parseInteger(args.n, 1, 1000000);
    if (parsed.error) {
      return { ok: false, error: parsed.error };
    }
    const undone = journal.undo(parsed.value);
    if (undone.error) {
      return { ok: false, error: undone.error };
    }
    registry.restore(undone.snapshot);
    return { ok: true, lines: ["OK ROLLBACK n=" + parsed.value + " tick="
      + registry.getTick() + " players=" + registry.count()] };
  }

  return { init, register, equip, strike, step, rollback };
}

module.exports = { createOperations };
