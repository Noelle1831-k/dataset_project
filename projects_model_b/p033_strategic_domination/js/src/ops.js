"use strict";
const { MAX_INTEL, MAX_SUPPLY, MAX_TROOPS, TERRAINS, createTerritory, scoreOf, statusOf } = require("./domain");
const { ParseError, ID_RE, FACTION_RE, decodeInt } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
function rejectExtra(pairs, allowed) {
  if (Object.keys(pairs).some((key) => !allowed.includes(key))) throw new ParseError("ARG");
}
function requireKeys(pairs, keys) {
  keys.forEach((key) => { if (!(key in pairs)) throw new ParseError("ARG"); });
}
function readNumber(pairs, key, low, high, fallback) {
  if (!(key in pairs)) {
    if (fallback === undefined) throw new ParseError("ARG");
    return fallback;
  }
  const value = decodeInt(pairs[key]);
  if (value < low || value > high) throw new ParseError("RANGE");
  return value;
}
function readTerrain(value) {
  if (!TERRAINS.includes(value)) throw new ParseError("ARG");
  return value;
}
function createEngine() {
  const registry = createRegistry();
  let journal = createJournal();
  let round = 1;
  let name = "frontier";
  journal.push([], round);
  const commit = () => journal.push(registry.all(), round);
  const engine = {
    registry,
    get name() { return name; },
    get round() { return round; },
    historySize: () => journal.size(),
    init(pairs) {
      rejectExtra(pairs, ["name"]);
      const next = pairs.name === undefined ? "frontier" : pairs.name;
      if (!FACTION_RE.test(next)) throw new ParseError("ARG");
      name = next; round = 1; registry.clear();
      journal = createJournal(); journal.push([], round);
      return `OK INIT name=${name} round=1 count=0`;
    },
    register(pairs) {
      rejectExtra(pairs, ["id", "faction", "terrain", "troops", "supply", "intel"]);
      requireKeys(pairs, ["id", "faction", "terrain", "troops", "supply"]);
      if (!ID_RE.test(pairs.id) || !FACTION_RE.test(pairs.faction)) throw new ParseError("ARG");
      const item = createTerritory(pairs.id, pairs.faction, readTerrain(pairs.terrain),
        readNumber(pairs, "troops", 0, MAX_TROOPS), readNumber(pairs, "supply", 0, MAX_SUPPLY),
        readNumber(pairs, "intel", 0, MAX_INTEL, 0));
      if (registry.has(item.tid)) throw new ParseError("DUP");
      if (!registry.add(item)) throw new ParseError("FULL");
      commit();
      return `OK REGISTER id=${item.tid} count=${registry.count()}`;
    },
    update(pairs) {
      rejectExtra(pairs, ["id", "troops", "supply", "intel", "terrain"]);
      if (!("id" in pairs)) throw new ParseError("ARG");
      const item = registry.get(pairs.id);
      if (item === undefined) throw new ParseError("NOTFOUND");
      if (Object.keys(pairs).length === 1) throw new ParseError("ARG");
      let troops = item.troops, supply = item.supply, intel = item.intel, terrain = item.terrain;
      if ("troops" in pairs) troops = readNumber(pairs, "troops", 0, MAX_TROOPS);
      if ("supply" in pairs) supply = readNumber(pairs, "supply", 0, MAX_SUPPLY);
      if ("intel" in pairs) intel = readNumber(pairs, "intel", 0, MAX_INTEL);
      if ("terrain" in pairs) terrain = readTerrain(pairs.terrain);
      item.troops = troops; item.supply = supply; item.intel = intel; item.terrain = terrain;
      commit();
      return `OK UPDATE id=${item.tid} score=${scoreOf(item)} status=${statusOf(item)}`;
    },
    advance(pairs) {
      rejectExtra(pairs, ["id", "op", "amount"]);
      requireKeys(pairs, ["id", "op"]);
      const item = registry.get(pairs.id);
      if (item === undefined) throw new ParseError("NOTFOUND");
      const op = pairs.op;
      const amount = readNumber(pairs, "amount", 10, 500, 100);
      if (op === "assault") {
        if (item.troops < amount) throw new ParseError("STATE");
        item.troops -= amount; item.supply = Math.min(MAX_SUPPLY, item.supply + amount * 2);
      } else if (op === "recon") {
        const cost = Math.floor(amount / 2);
        if (item.supply < cost) throw new ParseError("STATE");
        item.supply -= cost; item.intel = Math.min(MAX_INTEL, item.intel + Math.floor(amount / 3));
      } else if (op === "fortify") {
        const cost = amount * 2;
        if (item.supply < cost) throw new ParseError("STATE");
        item.supply -= cost; item.troops = Math.min(MAX_TROOPS, item.troops + amount * 3);
      } else throw new ParseError("ARG");
      round += 1; commit();
      return `OK ADVANCE id=${item.tid} op=${op} amount=${amount} round=${round} score=${scoreOf(item)} status=${statusOf(item)}`;
    },
    remove(pairs) {
      rejectExtra(pairs, ["id"]);
      requireKeys(pairs, ["id"]);
      if (!registry.remove(pairs.id)) throw new ParseError("NOTFOUND");
      commit();
      return `OK REMOVE id=${pairs.id} count=${registry.count()}`;
    },
    rollback(pairs) {
      rejectExtra(pairs, ["steps"]);
      const steps = readNumber(pairs, "steps", 1, 64, 1);
      const restored = journal.rollback(steps);
      if (restored === undefined) throw new ParseError("EMPTY");
      round = restored.round; registry.clear();
      restored.items.forEach((item) => registry.add(item));
      return `OK ROLLBACK steps=${steps} round=${round} count=${registry.count()}`;
    },
  };
  return engine;
}
module.exports = { createEngine };
