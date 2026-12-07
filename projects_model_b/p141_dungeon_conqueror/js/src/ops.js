"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function withAlert(hero, lines) {
  // Threshold policy: flag heroes below 40% of maximum HP.
  if (hero.hp * 10 < hero.maxhp * 4) {
    lines.push("ALERT id=" + hero.hid + " hp=" + hero.hp + " max=" + hero.maxhp);
  }
  return lines;
}

function createEngine() {
  // Command interpreter owning the repository and snapshot journal.
  const registry = createRegistry();
  const journal = createJournal();
  let started = false;

  function init(pairs) {
    if (!lexer.checkKeys(pairs, ["depth"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    let depth = 10;
    if (pairs.depth !== undefined) {
      const decoded = lexer.asInt(pairs.depth);
      if (decoded.error !== null || !lexer.inRange(decoded.value, 1, domain.MAX_DEPTH)) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      depth = decoded.value;
    }
    registry.clear(depth);
    journal.reset(registry.exportSnapshot());
    started = true;
    return { ok: true, lines: ["OK INIT depth=" + depth + " seq=0"] };
  }

  function register(pairs) {
    if (!lexer.requireKeys(pairs, ["name", "class"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (!lexer.checkKeys(pairs, ["name", "class"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const name = pairs.name;
    if (name.length > 16 || name.indexOf("=") >= 0 || /[^A-Za-z0-9_.-]/.test(name)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const klass = lexer.asUpper(pairs.class);
    if (klass.error !== null || !domain.isClass(klass.value)) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (registry.isFull()) {
      return { ok: false, lines: ["ERR LIMIT"] };
    }
    const hero = registry.add(name, klass.value);
    const seq = journal.bump(registry.exportSnapshot());
    return {
      ok: true,
      lines: ["OK REGISTER id=" + hero.hid + " name=" + hero.name
        + " class=" + hero.klass + " hp=" + hero.hp + " seq=" + seq],
    };
  }

  function explore(pairs) {
    if (!lexer.requireKeys(pairs, ["id"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (!lexer.checkKeys(pairs, ["id", "rooms"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const hid = lexer.asInt(pairs.id);
    if (hid.error !== null) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    let rooms = 1;
    if (pairs.rooms !== undefined) {
      const decoded = lexer.asInt(pairs.rooms);
      if (decoded.error !== null || !lexer.inRange(decoded.value, 1, 20)) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      rooms = decoded.value;
    }
    const hero = registry.get(hid.value);
    if (hero === undefined) {
      return { ok: false, lines: ["ERR NOTFOUND"] };
    }
    const roomYield = ((registry.state.depth * 7) + (hid.value * 3) + (rooms * 5)) % 11 + 1;
    let steps = Math.min(rooms, registry.state.depth - hero.depth);
    steps = steps < 0 ? 0 : steps;
    const gold = roomYield * steps;
    hero.depth += steps;
    hero.gold += gold;
    hero.score += 6 * steps;
    hero.hp = domain.clampHp(hero.hp - 2 * steps);
    let ambush = 0;
    if (steps > 0 && (hero.depth + hid.value) % 3 === 0) {
      ambush = 1;
      hero.hp = domain.clampHp(hero.hp - (4 + Math.floor(hero.depth / 2)));
      hero.score += 8;
    }
    const seq = journal.bump(registry.exportSnapshot());
    const lines = ["OK EXPLORE id=" + hid.value + " depth=" + hero.depth
      + " rooms=" + steps + " gold=" + gold + " hp=" + hero.hp
      + " ambush=" + ambush + " seq=" + seq];
    return { ok: true, lines: withAlert(hero, lines) };
  }

  function fight(pairs) {
    if (!lexer.requireKeys(pairs, ["id"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (!lexer.checkKeys(pairs, ["id", "power"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const hid = lexer.asInt(pairs.id);
    if (hid.error !== null) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    let power = 0;
    if (pairs.power !== undefined) {
      const decoded = lexer.asInt(pairs.power);
      if (decoded.error !== null || !lexer.inRange(decoded.value, 0, 99)) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      power = decoded.value;
    }
    const hero = registry.get(hid.value);
    if (hero === undefined) {
      return { ok: false, lines: ["ERR NOTFOUND"] };
    }
    const monster = domain.monsterPower(hero.depth, hid.value);
    const attack = domain.attackValue(hero, power);
    let result = "LOSS";
    if (attack >= monster) {
      result = "WIN";
      hero.gold += 5 + hero.depth * 2;
      hero.score += 20 + hero.depth * 3;
      hero.hp = domain.clampHp(hero.hp - Math.floor(monster / 6));
    } else {
      hero.score += 5;
      hero.hp = domain.clampHp(hero.hp - Math.floor(monster / 3));
    }
    const seq = journal.bump(registry.exportSnapshot());
    const lines = ["OK FIGHT id=" + hid.value + " result=" + result
      + " attack=" + attack + " monster=" + monster + " gold=" + hero.gold
      + " hp=" + hero.hp + " seq=" + seq];
    return { ok: true, lines: withAlert(hero, lines) };
  }

  function loot(pairs) {
    if (!lexer.requireKeys(pairs, ["id"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (!lexer.checkKeys(pairs, ["id", "amount"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const hid = lexer.asInt(pairs.id);
    if (hid.error !== null) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    let amount = 0;
    if (pairs.amount !== undefined) {
      const decoded = lexer.asInt(pairs.amount);
      if (decoded.error !== null || !lexer.inRange(decoded.value, 0, 500)) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      amount = decoded.value;
    }
    const hero = registry.get(hid.value);
    if (hero === undefined) {
      return { ok: false, lines: ["ERR NOTFOUND"] };
    }
    const cap = registry.state.depth * 10 + 5;
    const award = amount <= cap ? amount : cap;
    hero.gold += award;
    hero.score += Math.floor(award / 2);
    const seq = journal.bump(registry.exportSnapshot());
    return {
      ok: true,
      lines: ["OK LOOT id=" + hid.value + " amount=" + award
        + " gold=" + hero.gold + " seq=" + seq],
    };
  }

  function rollback(pairs) {
    if (!lexer.requireKeys(pairs, ["to"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    if (!lexer.checkKeys(pairs, ["to"])) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const target = lexer.asInt(pairs.to);
    if (target.error !== null || !lexer.inRange(target.value, 0, journal.seqOf())) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    const snapshot = journal.restore(target.value);
    if (snapshot === null) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    registry.loadSnapshot(snapshot);
    return { ok: true, lines: ["OK ROLLBACK to=" + target.value + " seq=" + target.value] };
  }

  function report(pairs) {
    const mode = lexer.asUpper(pairs.mode);
    if (mode.error !== null) {
      return { ok: false, lines: ["ERR ARG"] };
    }
    let result = null;
    if (mode.value === "STATE") {
      if (!lexer.checkKeys(pairs, ["mode"])) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      result = metrics.renderState(registry, journal.seqOf());
    } else if (mode.value === "COUNT") {
      if (!lexer.checkKeys(pairs, ["mode"])) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      result = metrics.renderCount(registry, journal.seqOf());
    } else if (mode.value === "STATS") {
      if (!lexer.checkKeys(pairs, ["mode"])) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      result = metrics.renderStats(registry);
    } else if (mode.value === "BOARD") {
      if (!lexer.checkKeys(pairs, ["mode", "k"])) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      result = search.renderBoard(registry, pairs);
    } else if (mode.value === "FILTER") {
      if (!lexer.checkKeys(pairs, ["mode", "class", "min_gold", "limit", "sort"])) {
        return { ok: false, lines: ["ERR ARG"] };
      }
      result = search.evaluateFilter(registry, pairs);
    }
    return result === null ? { ok: false, lines: ["ERR ARG"] } : result;
  }

  function apply(verb, pairs) {
    // Route one parsed command, returning { ok, lines }.
    if (verb === "INIT") {
      return init(pairs);
    }
    if (!started) {
      return { ok: false, lines: ["ERR STATE"] };
    }
    if (verb === "REGISTER") {
      return register(pairs);
    }
    if (verb === "EXPLORE") {
      return explore(pairs);
    }
    if (verb === "FIGHT") {
      return fight(pairs);
    }
    if (verb === "LOOT") {
      return loot(pairs);
    }
    if (verb === "ROLLBACK") {
      return rollback(pairs);
    }
    if (verb === "REPORT") {
      return report(pairs);
    }
    return { ok: false, lines: ["ERR SYNTAX"] };
  }

  return { apply, registry, journal };
}

module.exports = { createEngine };
