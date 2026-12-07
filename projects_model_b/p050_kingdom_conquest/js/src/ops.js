"use strict";

const domain = require("./domain");
const { LexError, parseIntToken, parseWord } = require("./lexer");

function hasKey(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function onlyKeys(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new LexError("ARG");
  }
}

function intArg(args, key, fallback) {
  if (!hasKey(args, key)) {
    if (fallback === null) throw new LexError("ARG");
    return fallback;
  }
  return parseIntToken(args[key]);
}

function createEngine(repository, journal) {
  function applyInit(args) {
    onlyKeys(args, ["gold", "food", "wood", "pop", "land"]);
    if (repository.initialized()) throw new LexError("CONFLICT");
    const gold = intArg(args, "gold", 600);
    const food = intArg(args, "food", 400);
    const wood = intArg(args, "wood", 300);
    const pop = intArg(args, "pop", 120);
    const land = intArg(args, "land", 6);
    for (const value of [gold, food, wood]) {
      if (value < 0 || value > domain.RESOURCE_MAX) throw new LexError("RANGE");
    }
    if (pop < 0 || pop > 100000 || land < 1 || land > 100) throw new LexError("RANGE");
    journal.record("INIT", repository.state);
    repository.start(gold, food, wood, pop, land);
    return ["OK INIT turn=1 gold=" + gold + " food=" + food + " wood=" + wood
      + " pop=" + pop + " land=" + land + " cap=" + repository.capacity()];
  }

  function applyDevelop(args) {
    onlyKeys(args, ["kind", "n"]);
    if (!hasKey(args, "kind")) throw new LexError("ARG");
    const kind = parseWord(args.kind);
    if (!domain.DEVELOP_KINDS.includes(kind)) throw new LexError("ARG");
    const count = intArg(args, "n", 1);
    if (count < 1 || count > 500) throw new LexError("RANGE");
    const state = repository.state;
    if (hasKey(domain.BUILDING_COSTS, kind)) {
      const cost = domain.BUILDING_COSTS[kind];
      if (state.gold < cost[0] * count || state.wood < cost[1] * count) throw new LexError("RESOURCE");
      journal.record("DEVELOP", state);
      state.gold -= cost[0] * count;
      state.wood -= cost[1] * count;
      const field = domain.BUILDING_FIELD[kind];
      state[field] += count;
    } else {
      const cost = domain.UNIT_COSTS[kind];
      if (state.gold < cost[0] * count || state.food < cost[1] * count) throw new LexError("RESOURCE");
      if (repository.troops() + count > repository.capacity()) throw new LexError("RANGE");
      journal.record("DEVELOP", state);
      state.gold -= cost[0] * count;
      state.food -= cost[1] * count;
      const field = domain.UNIT_FIELD[kind];
      state[field] += count;
    }
    repository.bump("develops");
    return ["OK DEVELOP kind=" + kind + " n=" + count + " gold=" + state.gold
      + " food=" + state.food + " wood=" + state.wood
      + " troops=" + repository.troops() + " cap=" + repository.capacity()];
  }

  function applyMarch(args) {
    onlyKeys(args, ["target", "inf", "arc", "cav"]);
    const target = intArg(args, "target", null);
    if (target < 1 || target > 8) throw new LexError("NOT_FOUND");
    if (repository.owns(target)) throw new LexError("CONFLICT");
    const inf = intArg(args, "inf", 0);
    const arc = intArg(args, "arc", 0);
    const cav = intArg(args, "cav", 0);
    const state = repository.state;
    if (inf < 0 || arc < 0 || cav < 0) throw new LexError("RANGE");
    if (inf > state.inf || arc > state.arc || cav > state.cav) throw new LexError("RANGE");
    const sent = inf + arc + cav;
    if (sent === 0) throw new LexError("ARG");
    const row = domain.provinceOf(target);
    const power = 3 * inf + 5 * arc + 8 * cav;
    const defense = row[2];
    journal.record("MARCH", state);
    state.marches += 1;
    let losses;
    let survivors;
    let loot;
    let result;
    if (power >= defense) {
      losses = Math.floor((defense * sent) / (power + defense));
      survivors = sent - losses;
      let remaining = losses;
      for (const [amount, field] of [[inf, "inf"], [arc, "arc"], [cav, "cav"]]) {
        const take = Math.min(amount, remaining);
        remaining -= take;
        state[field] -= take;
      }
      state.gold += row[4];
      repository.annex(target, 2);
      state.wins += 1;
      loot = row[4];
      result = "win";
    } else {
      losses = sent;
      survivors = 0;
      state.inf -= inf;
      state.arc -= arc;
      state.cav -= cav;
      state.losses += 1;
      loot = 0;
      result = "loss";
    }
    return ["OK MARCH target=" + target + " result=" + result + " power=" + power
      + " def=" + defense + " losses=" + losses + " survivors=" + survivors
      + " loot=" + loot + " owned=" + state.owned.length];
  }

  function applyTick() {
    const state = repository.state;
    state.gold += state.market * 18;
    state.food += state.farm * 30;
    state.wood += state.lumber * 25;
    state.food -= Math.floor(state.pop / 10) + Math.floor(repository.troops() / 2);
    state.gold -= Math.floor(repository.troops() / 4);
    if (state.food < 0) {
      state.food = 0;
      state.pop -= Math.floor(state.pop / 20);
    } else {
      state.pop += state.land * 3 + 1;
      if (state.pop > state.land * 40) state.pop = state.land * 40;
    }
    if (state.gold < 0) state.gold = 0;
    state.turn += 1;
  }

  function applyStep(args) {
    onlyKeys(args, ["n"]);
    const ticks = intArg(args, "n", 1);
    if (ticks < 1 || ticks > 50) throw new LexError("RANGE");
    journal.record("STEP", repository.state);
    repository.state.steps += 1;
    for (let i = 0; i < ticks; i += 1) applyTick();
    const state = repository.state;
    return ["OK STEP turn=" + state.turn + " gold=" + state.gold + " food=" + state.food
      + " wood=" + state.wood + " pop=" + state.pop + " troops=" + repository.troops()];
  }

  function applyUndo(args) {
    onlyKeys(args, []);
    const entry = journal.rollback();
    if (entry === null) throw new LexError("EMPTY");
    repository.state = journal.restore(entry.snapshot);
    const state = repository.state;
    return ["OK UNDO op=" + entry.op + " turn=" + state.turn + " gold=" + state.gold
      + " food=" + state.food + " wood=" + state.wood];
  }

  return { applyInit, applyDevelop, applyMarch, applyStep, applyUndo };
}

module.exports = { createEngine };
