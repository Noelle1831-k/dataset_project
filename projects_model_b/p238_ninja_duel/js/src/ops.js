"use strict";

const L = require("./lexer");
const D = require("./domain");
const R = require("./registry");
const J = require("./journal");

const HEAVY_HIT = 150;
const LOW_HP_PCT = 20;

function computeDamage(actor, target, move, tick) {
  const defended = move === "shuriken" ? Math.floor(target.dfn / 2) : target.dfn;
  let raw = Math.floor(actor.atk * 100 / (100 + defended));
  if (D.styleBeats(actor.style, target.style)) {
    raw = Math.floor(raw * 125 / 100);
  }
  if (target.guard === 1 && move !== "feint") {
    raw = Math.floor(raw * 70 / 100);
  }
  if (tick >= D.FATIGUE_TICK) {
    raw = Math.floor(raw * 110 / 100);
  }
  const factor = move === "strike" ? 100 : (move === "shuriken" ? 90 : 50);
  const damage = Math.floor(raw * factor / 100);
  return damage >= 1 ? damage : 1;
}

function createEngine() {
  const registry = R.createRegistry();
  const journal = J.createJournal();

  function register(pairs) {
    const keys = ["id", "hp", "atk", "def", "spd", "style"];
    L.requirePairs(pairs, keys, keys);
    const id = L.decodeId(pairs.id);
    const hp = L.decodeInt(pairs.hp, 1, 9999);
    const atk = L.decodeInt(pairs.atk, 1, 999);
    const dfn = L.decodeInt(pairs.def, 0, 999);
    const spd = L.decodeInt(pairs.spd, 0, 999);
    const style = L.decodeChoice(pairs.style, D.STYLES);
    if (R.getNinja(registry, id) !== undefined) {
      throw new L.LexError("DUPLICATE");
    }
    if (registry.ninjas.size >= D.MAX_NINJAS) {
      throw new L.LexError("LIMIT");
    }
    J.pushFrame(journal, "REGISTER", R.cloneRegistry(registry));
    const ninja = D.makeNinja(id, hp, atk, dfn, spd, style);
    if (!D.validNinja(ninja)) {
      throw new L.LexError("ARG");
    }
    R.addNinja(registry, ninja);
    return ["OK REGISTER id=" + id + " hp=" + hp + " atk=" + atk + " def=" + dfn +
      " spd=" + spd + " style=" + style];
  }

  function startDuel(pairs) {
    L.requirePairs(pairs, ["a", "b"], ["a", "b"]);
    const left = R.getNinja(registry, L.decodeId(pairs.a));
    const right = R.getNinja(registry, L.decodeId(pairs.b));
    if (left === undefined || right === undefined) {
      throw new L.LexError("NOT_FOUND");
    }
    if (left.id === right.id) {
      throw new L.LexError("ARG");
    }
    if (left.status !== D.STATUS_READY || right.status !== D.STATUS_READY) {
      throw new L.LexError("STATE");
    }
    J.pushFrame(journal, "DUEL", R.cloneRegistry(registry));
    left.status = D.STATUS_DUELING;
    right.status = D.STATUS_DUELING;
    left.guard = 0;
    right.guard = 0;
    registry.duels.push({ a: left.id, b: right.id, tick: 0 });
    return ["OK DUEL a=" + left.id + " b=" + right.id + " tick=0"];
  }

  function act(pairs) {
    L.requirePairs(pairs, ["id", "move"], ["id", "move"]);
    const actor = R.getNinja(registry, L.decodeId(pairs.id));
    if (actor === undefined) {
      throw new L.LexError("NOT_FOUND");
    }
    const move = L.decodeChoice(pairs.move, D.MOVES);
    if (actor.status !== D.STATUS_DUELING) {
      throw new L.LexError("STATE");
    }
    const duel = R.findDuel(registry, actor.id);
    if (duel === undefined) {
      throw new L.LexError("STATE");
    }
    if (move === "shuriken" && actor.style !== "shuriken") {
      throw new L.LexError("MOVE");
    }
    const target = R.getNinja(registry, duel.a === actor.id ? duel.b : duel.a);
    if (target === undefined) {
      throw new L.LexError("STATE");
    }
    J.pushFrame(journal, "ACT", R.cloneRegistry(registry));
    duel.tick += 1;
    const tick = duel.tick;
    if (move === "guard") {
      actor.guard = 1;
      return ["OK ACT id=" + actor.id + " move=guard tick=" + tick + " target=" + target.id];
    }
    const damage = computeDamage(actor, target, move, tick);
    actor.guard = 0;
    if (move === "feint") {
      target.guard = 0;
    }
    target.hp = Math.max(0, target.hp - damage);
    const lines = ["HIT id=" + actor.id + " target=" + target.id + " dmg=" + damage +
      " hp=" + target.hp + " tick=" + tick];
    if (damage >= HEAVY_HIT) {
      lines.push("ALERT heavy_hit id=" + actor.id + " target=" + target.id + " dmg=" + damage);
    }
    if (target.hp === 0) {
      target.status = D.STATUS_DEFEATED;
      actor.status = D.STATUS_READY;
      actor.wins += 1;
      R.closeDuel(registry, actor.id);
      lines.push("WINNER id=" + actor.id + " loser=" + target.id + " rounds=" + tick);
    } else if (D.pctHp(target) <= LOW_HP_PCT) {
      lines.push("ALERT low_hp id=" + target.id + " hp=" + target.hp + " pct=" + D.pctHp(target));
    }
    return lines;
  }

  function rollbackCommand(pairs) {
    L.requirePairs(pairs, ["n"], ["n"]);
    const count = L.decodeInt(pairs.n, 1, 1000000);
    const depth = J.rollback(registry, journal, count);
    return ["OK ROLLBACK n=" + count + " seq=" + depth];
  }

  return { registry, journal, register, duel: startDuel, act, rollback: rollbackCommand };
}

module.exports = { HEAVY_HIT, LOW_HP_PCT, computeDamage, createEngine };
