"use strict";

const { createWorld, createUnit, inBounds, unitScore, validUnitFields } = require("./domain");
const { parseIntStrict, parseWord, parseTeam, requireKeys, rejectKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  let world = createWorld();
  const registry = createRegistry();
  const journal = createJournal();

  function snapshot() {
    const header = {
      rows: world.rows,
      cols: world.cols,
      budget: world.budget,
      limit: world.limit,
      goal_r: world.goal_r,
      goal_c: world.goal_c,
      energy: world.energy,
      tick: world.tick,
      claimed_by: world.claimed_by,
      claimed_team: world.claimed_team,
      ready: world.ready,
    };
    return { world: header, units: registry.snapshot() };
  }

  function restore(snap) {
    world = createWorld(snap.world);
    registry.restore(snap.units);
  }

  function initialize(pairs) {
    const err = rejectKeys(pairs, ["rows", "cols", "budget", "limit", "goal_r", "goal_c"]);
    if (err) {
      return { err, lines: [] };
    }
    const values = { rows: 5, cols: 5, budget: 100, limit: 10, goal_r: 0, goal_c: 0 };
    for (const key of Object.keys(values)) {
      if (Object.prototype.hasOwnProperty.call(pairs, key)) {
        const value = parseIntStrict(pairs[key], 0, 1000000000);
        if (value === null) {
          return { err: "ARG", lines: [] };
        }
        values[key] = value;
      }
    }
    if (values.rows < 1 || values.cols < 1 || values.rows > 20 || values.cols > 20) {
      return { err: "ARG", lines: [] };
    }
    if (values.limit > 100000 || values.goal_r >= values.rows || values.goal_c >= values.cols) {
      return { err: "ARG", lines: [] };
    }
    world = createWorld({
      rows: values.rows,
      cols: values.cols,
      budget: values.budget,
      limit: values.limit,
      goal_r: values.goal_r,
      goal_c: values.goal_c,
      energy: values.budget,
      tick: 0,
      claimed_by: "",
      claimed_team: "",
      ready: true,
    });
    registry.clear();
    journal.reset(snapshot());
    return {
      err: null,
      lines: [`INIT ${world.rows} ${world.cols} ${world.goal_r} ${world.goal_c} ${world.energy}`],
    };
  }

  function addUnit(pairs) {
    if (!world.ready) {
      return { err: "INIT", lines: [] };
    }
    const required = ["id", "team", "r", "c", "power", "cost"];
    const err = requireKeys(pairs, required) || rejectKeys(pairs, required);
    if (err) {
      return { err, lines: [] };
    }
    const uid = parseWord(pairs.id);
    const team = parseTeam(pairs.team);
    const r = parseIntStrict(pairs.r, 0, 19);
    const c = parseIntStrict(pairs.c, 0, 19);
    const power = parseIntStrict(pairs.power, 0, 10000);
    const cost = parseIntStrict(pairs.cost, 0, 1000);
    if (uid === null || team === null || r === null || c === null || power === null || cost === null) {
      return { err: "ARG", lines: [] };
    }
    if (!inBounds(world, r, c)) {
      return { err: "BOUNDS", lines: [] };
    }
    if (registry.get(uid) !== null) {
      return { err: "DUP", lines: [] };
    }
    if (registry.size >= 64) {
      return { err: "FULL", lines: [] };
    }
    if (registry.occupied(r, c)) {
      return { err: "OCCUPIED", lines: [] };
    }
    if (validUnitFields(team, r, c, power, cost) !== 0) {
      return { err: "ARG", lines: [] };
    }
    registry.add(createUnit(uid, team, r, c, power, cost));
    journal.record(snapshot());
    return { err: null, lines: [`ADD ${uid} ${team} ${r} ${c} ${power}`] };
  }

  function moveUnit(pairs) {
    if (!world.ready) {
      return { err: "INIT", lines: [] };
    }
    const err = requireKeys(pairs, ["id", "dr", "dc"]) ||
      rejectKeys(pairs, ["id", "dr", "dc"]);
    if (err) {
      return { err, lines: [] };
    }
    const uid = parseWord(pairs.id);
    const dr = parseIntStrict(pairs.dr, -3, 3);
    const dc = parseIntStrict(pairs.dc, -3, 3);
    if (uid === null || dr === null || dc === null || (dr === 0 && dc === 0)) {
      return { err: "ARG", lines: [] };
    }
    const unit = registry.get(uid);
    if (unit === null) {
      return { err: "NOTFOUND", lines: [] };
    }
    if (world.tick >= world.limit) {
      return { err: "LIMIT", lines: [] };
    }
    if (world.energy < unit.cost) {
      return { err: "ENERGY", lines: [] };
    }
    const nr = unit.r + dr;
    const nc = unit.c + dc;
    if (!inBounds(world, nr, nc)) {
      return { err: "BOUNDS", lines: [] };
    }
    if (registry.occupied(nr, nc, uid)) {
      return { err: "OCCUPIED", lines: [] };
    }
    unit.r = nr;
    unit.c = nc;
    unit.moves += 1;
    world.energy -= unit.cost;
    world.tick += 1;
    if (world.claimed_by === "" && nr === world.goal_r && nc === world.goal_c) {
      world.claimed_by = uid;
      world.claimed_team = unit.team;
      unit.claimed = 1;
    }
    journal.record(snapshot());
    return {
      err: null,
      lines: [`MOVE ${uid} ${nr} ${nc} ${world.energy} ${unit.claimed}`],
    };
  }

  function undo(pairs) {
    if (!world.ready) {
      return { err: "INIT", lines: [] };
    }
    const err = rejectKeys(pairs, ["n"]);
    if (err) {
      return { err, lines: [] };
    }
    const steps = parseIntStrict(pairs.n === undefined ? "1" : pairs.n, 1, 64);
    if (steps === null) {
      return { err: "ARG", lines: [] };
    }
    const result = journal.undo(steps);
    if (result.err) {
      return { err: result.err, lines: [] };
    }
    restore(result.snapshot);
    return { err: null, lines: [`UNDO ${world.tick} ${steps}`] };
  }

  function scoreOf(unit) {
    return unitScore(unit, world);
  }

  return {
    get world() { return world; },
    registry,
    journal,
    initialize,
    addUnit,
    moveUnit,
    undo,
    scoreOf,
    snapshot,
    restore,
  };
}

module.exports = { createEngine };
