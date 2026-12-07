"use strict";

const {
  EngineError,
  expectArgs,
  parseId,
  parseIntStrict,
  parseTeam,
  parseType,
  parseKind,
} = require("./parser");
const store = require("./store");

const MAX_TANKS = 200;
const MAX_POWERS = 100;

function initArena(state, args) {
  expectArgs(args, 2);
  const width = parseIntStrict(args[0], 2, 80);
  const height = parseIntStrict(args[1], 2, 80);
  store.initialize(state, width, height);
  return `OK INIT ${width} ${height}`;
}

function deploy(state, args) {
  expectArgs(args, 5);
  store.requireReady(state);
  const id = parseId(args[0]);
  const team = parseTeam(args[1]);
  const x = parseIntStrict(args[2], 0, state.w - 1);
  const y = parseIntStrict(args[3], 0, state.h - 1);
  const type = parseType(args[4]);
  if (store.findTank(state, id) !== undefined) {
    throw new EngineError("ID");
  }
  if (Object.keys(state.tanks).length >= MAX_TANKS) {
    throw new EngineError("FULL");
  }
  store.addTank(state, store.makeTank(id, team, x, y, type));
  return `OK DEPLOY ${id}`;
}

function drop(state, args) {
  expectArgs(args, 4);
  store.requireReady(state);
  const id = parseId(args[0]);
  const x = parseIntStrict(args[1], 0, state.w - 1);
  const y = parseIntStrict(args[2], 0, state.h - 1);
  const kind = parseKind(args[3]);
  if (store.findPower(state, id) !== undefined) {
    throw new EngineError("ID");
  }
  if (Object.keys(state.powers).length >= MAX_POWERS) {
    throw new EngineError("FULL");
  }
  store.addPower(state, { id, x, y, kind });
  return `OK DROP ${id}`;
}

function resolvePower(tank, power) {
  if (power.kind === "REP") {
    tank.hp = Math.min(tank.maxhp, tank.hp + 25);
  } else if (power.kind === "AMMO") {
    tank.ammo = Math.min(9, tank.ammo + 3);
  } else {
    tank.shield = Math.min(3, tank.shield + 1);
  }
  return ` PICK ${power.id} ${power.kind}`;
}

function move(state, args) {
  expectArgs(args, 3);
  store.requireReady(state);
  const id = parseId(args[0]);
  const dx = parseIntStrict(args[1], -3, 3);
  const dy = parseIntStrict(args[2], -3, 3);
  if (dx === 0 && dy === 0) {
    throw new EngineError("ARG");
  }
  const tank = store.findTank(state, id);
  if (tank === undefined) {
    throw new EngineError("NOTFOUND");
  }
  const nx = tank.x + dx;
  const ny = tank.y + dy;
  if (nx < 0 || nx >= state.w || ny < 0 || ny >= state.h) {
    throw new EngineError("BOUNDS");
  }
  if (store.tankAt(state, nx, ny, id) !== undefined) {
    throw new EngineError("OCCUPIED");
  }
  tank.x = nx;
  tank.y = ny;
  let suffix = "";
  const power = store.powerAt(state, nx, ny);
  if (power !== undefined) {
    store.removePower(state, power.id);
    suffix = resolvePower(tank, power);
  }
  return `OK MOVE ${id} ${nx} ${ny}${suffix}`;
}

function fire(state, args) {
  expectArgs(args, 2);
  store.requireReady(state);
  const shooterId = parseId(args[0]);
  const targetId = parseId(args[1]);
  const shooter = store.findTank(state, shooterId);
  const target = store.findTank(state, targetId);
  if (shooter === undefined || target === undefined) {
    throw new EngineError("NOTFOUND");
  }
  if (shooterId === targetId) {
    throw new EngineError("SELF");
  }
  if (shooter.team === target.team) {
    throw new EngineError("FRIENDLY");
  }
  if (shooter.ammo <= 0) {
    throw new EngineError("AMMO");
  }
  const distance = Math.abs(shooter.x - target.x) + Math.abs(shooter.y - target.y);
  if (distance > shooter.range) {
    throw new EngineError("RANGE");
  }
  shooter.ammo -= 1;
  let residual = shooter.attack;
  if (target.shield > 0) {
    target.shield -= 1;
    residual -= Math.min(residual, 6);
  }
  const damage = Math.max(0, residual - target.armor);
  const applied = Math.min(damage, target.hp);
  target.hp -= applied;
  shooter.damage += applied;
  state.team_damage[shooter.team] += applied;
  let message = `OK FIRE ${shooterId} ${targetId} ${applied}`;
  if (target.hp <= 0) {
    store.removeTank(state, targetId);
    state.destroyed += 1;
    state.team_kills[shooter.team] += 1;
    shooter.kills += 1;
    message += " DESTROYED";
  }
  return message;
}

module.exports = { initArena, deploy, drop, resolvePower, move, fire };
