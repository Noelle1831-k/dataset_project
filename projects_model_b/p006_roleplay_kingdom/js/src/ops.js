"use strict";

const { BUILD_TYPES, BUILD_COST, MAX_RESOURCE, MAX_POP, STANCES, clamp, buildKingdom } = require("./domain");
const { LexError, validAtom, parseUint, expectKeys } = require("./lexer");

function fail(code) {
  return { ok: false, code, lines: [] };
}

function createEngine(registry, journal) {
  let turns = 0;

  function capture() {
    journal.capture(registry, turns);
  }

  function register(params) {
    expectKeys(params, ["id", "name", "gold", "food", "troops", "pop"]);
    const kid = params.id;
    const name = params.name;
    if (!validAtom(kid, 16) || !validAtom(name, 20)) return fail("BAD_ARG");
    try {
      const gold = parseUint(params.gold);
      const food = parseUint(params.food);
      const troops = parseUint(params.troops);
      const pop = parseUint(params.pop);
      if (gold > MAX_RESOURCE || food > MAX_RESOURCE || troops > MAX_RESOURCE ||
          pop < 1 || pop > MAX_POP) return fail("BAD_ARG");
      if (registry.get(kid) !== undefined) return fail("DUPLICATE");
      if (registry.all().length >= registry.capacity) return fail("LIMIT");
      capture();
      registry.add(buildKingdom(kid, name, gold, food, troops, pop));
    } catch (err) {
      if (err instanceof LexError) return fail(err.code);
      throw err;
    }
    return { ok: true, code: "", lines: [`OK REGISTER id=${kid}`] };
  }

  function build(params) {
    expectKeys(params, ["id", "type"]);
    const kid = params.id;
    const kind = params.type;
    const kingdom = registry.get(kid);
    if (kingdom === undefined) return fail("NOT_FOUND");
    if (!BUILD_TYPES.includes(kind)) return fail("BAD_ARG");
    const [goldCost, foodCost] = BUILD_COST[kind];
    if (kingdom.gold < goldCost || kingdom.food < foodCost) return fail("INSUFFICIENT");
    capture();
    kingdom.gold -= goldCost;
    kingdom.food -= foodCost;
    kingdom[kind] += 1;
    kingdom.stability = clamp(kingdom.stability + 2, 0, 100);
    return { ok: true, code: "", lines: [`OK BUILD id=${kid} type=${kind}`] };
  }

  function act(params) {
    expectKeys(params, ["id", "action", "amount"]);
    const kid = params.id;
    const action = params.action;
    const kingdom = registry.get(kid);
    if (kingdom === undefined) return fail("NOT_FOUND");
    if (!["harvest", "train", "trade", "patrol"].includes(action)) return fail("BAD_ARG");
    let amount;
    try {
      amount = parseUint(params.amount);
    } catch (err) {
      if (err instanceof LexError) return fail(err.code);
      throw err;
    }
    if (amount < 1 || amount > 500) return fail("BAD_ARG");
    if (action === "train" && (kingdom.gold < amount * 2 || kingdom.food < amount)) return fail("INSUFFICIENT");
    if (action === "trade" && kingdom.food < amount * 2) return fail("INSUFFICIENT");
    if (action === "patrol" && kingdom.food < amount) return fail("INSUFFICIENT");
    capture();
    if (action === "harvest") {
      kingdom.food = clamp(kingdom.food + amount * (1 + Math.floor(kingdom.farm / 2)), 0, MAX_RESOURCE);
    } else if (action === "train") {
      kingdom.gold -= amount * 2;
      kingdom.food -= amount;
      kingdom.troops = clamp(kingdom.troops + amount, 0, MAX_RESOURCE);
    } else if (action === "trade") {
      kingdom.food -= amount * 2;
      kingdom.gold = clamp(kingdom.gold + amount + kingdom.market * 2, 0, MAX_RESOURCE);
    } else {
      kingdom.food -= amount;
      kingdom.stability = clamp(kingdom.stability + Math.floor(amount / 10) + 1, 0, 100);
    }
    return { ok: true, code: "", lines: [`OK ACT id=${kid} action=${action} amount=${amount}`] };
  }

  function step(params) {
    expectKeys(params, ["ticks"]);
    let ticks;
    try {
      ticks = parseUint(params.ticks);
    } catch (err) {
      if (err instanceof LexError) return fail(err.code);
      throw err;
    }
    if (ticks < 1 || ticks > 50) return fail("BAD_ARG");
    capture();
    for (let tick = 0; tick < ticks; tick += 1) {
      for (const k of registry.all()) {
        k.gold = clamp(k.gold + k.market * 4 + Math.floor(k.pop / 25), 0, MAX_RESOURCE);
        k.food = clamp(k.food + k.farm * 3 + Math.floor(k.pop / 40), 0, MAX_RESOURCE);
        const upkeep = Math.floor(k.troops / 5) + Math.floor(k.pop / 50);
        if (k.food >= upkeep) k.food -= upkeep;
        else { k.food = 0; k.stability = clamp(k.stability - 2, 0, 100); }
        k.pop = clamp(k.pop + Math.floor(k.pop / 50) + Math.floor(k.farm / 2), 1, MAX_POP);
        const counts = registry.relationCounts(k.kid);
        if (counts.wars > 0) k.stability = clamp(k.stability - counts.wars, 0, 100);
        else k.stability = clamp(k.stability + 1, 0, 100);
      }
    }
    turns += ticks;
    return { ok: true, code: "", lines: [`OK STEP ticks=${ticks}`] };
  }

  function diplomacy(params) {
    expectKeys(params, ["a", "b", "stance"]);
    const left = params.a;
    const right = params.b;
    const stance = params.stance;
    if (left === right) return fail("BAD_ARG");
    if (registry.get(left) === undefined || registry.get(right) === undefined) return fail("NOT_FOUND");
    if (!STANCES.includes(stance)) return fail("BAD_ARG");
    capture();
    registry.relationSet(left, right, stance);
    if (stance === "war" || stance === "ally") {
      const delta = stance === "war" ? -5 : 3;
      for (const kid of [left, right]) {
        const k = registry.get(kid);
        k.stability = clamp(k.stability + delta, 0, 100);
      }
    }
    return { ok: true, code: "", lines: [`OK DIPLOMACY a=${left} b=${right} stance=${stance}`] };
  }

  function rollback(params) {
    expectKeys(params, ["steps"]);
    let steps;
    try {
      steps = parseUint(params.steps);
    } catch (err) {
      if (err instanceof LexError) return fail(err.code);
      throw err;
    }
    if (steps < 1 || steps > 32) return fail("BAD_ARG");
    const result = journal.rollback(steps, registry);
    if (!result.ok) return fail(result.code);
    turns = result.turns;
    return { ok: true, code: "", lines: [`OK ROLLBACK steps=${steps}`] };
  }

  return { register, build, act, step, diplomacy, rollback, registry, journal, get turns() { return turns; } };
}

module.exports = { createEngine };
