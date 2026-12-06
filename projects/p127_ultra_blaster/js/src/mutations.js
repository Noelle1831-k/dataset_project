"use strict";

const history = require("./history");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const UPGRADE_COST = { HULL: 30, FUEL: 15, BLASTER: 50 };
const UPGRADE_STEP = { HULL: 10, FUEL: 20, BLASTER: 1 };
const UPGRADE_CAP = { HULL: store.HULL_CAP, FUEL: store.FUEL_CAP, BLASTER: store.LEVEL_CAP };

function guard(state) {
  if (state.over) {
    return parser.fail("GAME_OVER");
  }
  return null;
}

function opSpawn(state, hist, args) {
  const blocked = guard(state);
  if (blocked !== null) {
    return blocked;
  }
  if (args.length !== 5) {
    return parser.fail("ARGS");
  }
  const eid = parser.parseId(args[0]);
  if (eid === null) {
    return parser.fail("SYNTAX");
  }
  const x = parser.boundedUint(args[1], 0, state.width - 1);
  const y = parser.boundedUint(args[2], 0, state.height - 1);
  const hp = parser.boundedUint(args[3], 1, 9999);
  const value = parser.boundedUint(args[4], 0, 9999);
  if (x === null || y === null || hp === null || value === null) {
    return parser.fail("DOMAIN");
  }
  if (store.findEnemy(state, eid) !== null) {
    return parser.fail("DUPLICATE");
  }
  history.record(hist, state);
  state.enemies.push(store.newEnemy(eid, x, y, hp, value));
  return "OK SPAWN " + eid;
}

function opMove(state, hist, args) {
  const blocked = guard(state);
  if (blocked !== null) {
    return blocked;
  }
  if (args.length !== 2) {
    return parser.fail("ARGS");
  }
  const dx = parser.bounded(args[0], -10, 10);
  const dy = parser.bounded(args[1], -10, 10);
  if (dx === null || dy === null) {
    return parser.fail("DOMAIN");
  }
  const cost = Math.abs(dx) + Math.abs(dy);
  if (cost > state.fuel) {
    return parser.fail("FUEL");
  }
  history.record(hist, state);
  state.fuel -= cost;
  state.tick += 1;
  state.px = store.clamp(state.px + dx, 0, state.width - 1);
  state.py = store.clamp(state.py + dy, 0, state.height - 1);
  const alive = store.aliveEnemies(state);
  for (let i = 0; i < alive.length; i += 1) {
    const enemy = alive[i];
    if (query.chebyshev(enemy.x, enemy.y, state.px, state.py) <= 1) {
      let damage = enemy.hp;
      if (damage < 2) {
        damage = 2;
      }
      state.hull -= damage;
      state.collisions += 1;
    }
  }
  if (state.hull <= 0) {
    state.hull = 0;
    state.over = true;
  }
  return "OK MOVE " + state.px + " " + state.py + " " + state.hull;
}

function opFire(state, hist, args) {
  const blocked = guard(state);
  if (blocked !== null) {
    return blocked;
  }
  if (args.length !== 1) {
    return parser.fail("ARGS");
  }
  const eid = parser.parseId(args[0]);
  if (eid === null) {
    return parser.fail("SYNTAX");
  }
  const enemy = store.findEnemy(state, eid);
  if (enemy === null || !enemy.alive) {
    return parser.fail("NO_TARGET");
  }
  const reach = 2 + state.level;
  if (query.chebyshev(enemy.x, enemy.y, state.px, state.py) > reach) {
    return parser.fail("RANGE");
  }
  history.record(hist, state);
  enemy.alive = false;
  state.kills += 1;
  state.score += enemy.value + 2 * enemy.hp;
  state.credits += enemy.value;
  state.tick += 1;
  if (state.kills % 5 === 0 && state.level < store.LEVEL_CAP) {
    state.level += 1;
  }
  return "OK FIRE " + eid + " " + state.score;
}

function opUpgrade(state, hist, args) {
  const blocked = guard(state);
  if (blocked !== null) {
    return blocked;
  }
  if (args.length !== 2) {
    return parser.fail("ARGS");
  }
  const kind = args[0].toUpperCase();
  if (!(kind in UPGRADE_COST)) {
    return parser.fail("DOMAIN");
  }
  const units = parser.boundedUint(args[1], 1, 10);
  if (units === null) {
    return parser.fail("DOMAIN");
  }
  const cost = UPGRADE_COST[kind] * units;
  if (cost > state.credits) {
    return parser.fail("CREDITS");
  }
  if (kind === "HULL" && state.hull >= store.HULL_CAP) {
    return parser.fail("CAP");
  }
  if (kind === "FUEL" && state.fuel >= store.FUEL_CAP) {
    return parser.fail("CAP");
  }
  if (kind === "BLASTER" && state.level >= store.LEVEL_CAP) {
    return parser.fail("CAP");
  }
  history.record(hist, state);
  state.credits -= cost;
  state.tick += 1;
  if (kind === "HULL") {
    state.hull = store.clamp(state.hull + UPGRADE_STEP[kind] * units, 0, store.HULL_CAP);
  } else if (kind === "FUEL") {
    state.fuel = store.clamp(state.fuel + UPGRADE_STEP[kind] * units, 0, store.FUEL_CAP);
  } else {
    state.level = store.clamp(state.level + units, 1, store.LEVEL_CAP);
  }
  return "OK UPGRADE " + kind + " " + state.level;
}

module.exports = { guard, opSpawn, opMove, opFire, opUpgrade };
