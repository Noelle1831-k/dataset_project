"use strict";

// State transitions: init, deploy, upgrade, retire and tick combat.

const { MAX_LEVEL, MAX_ENEMIES, RIFLES, findRifle, inBounds, parseInteger, validId } = require("./parser");
const { selectTarget } = require("./ranking");

function cmdInit(state, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const w = parseInteger(args[0]);
  const h = parseInteger(args[1]);
  const hp = parseInteger(args[2]);
  const credits = parseInteger(args[3]);
  if (w === null || h === null || hp === null || credits === null) {
    return ["ERR ARG"];
  }
  if (w < 1 || w > 40 || h < 1 || h > 40) {
    return ["ERR BOUNDS"];
  }
  if (hp < 1 || hp > 100000 || credits < 0 || credits > 1000000) {
    return ["ERR ARG"];
  }
  state.reset(w, h, hp, credits);
  return [`OK INIT W=${w} H=${h} BASE=${hp} CREDITS=${credits}`];
}

function cmdDeploy(state, args) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const uid = args[0];
  const x = parseInteger(args[1]);
  const y = parseInteger(args[2]);
  if (!validId(uid) || x === null || y === null) {
    return ["ERR ARG"];
  }
  const idx = findRifle(args[3]);
  if (idx < 0) {
    return ["ERR RIFLE"];
  }
  if (!inBounds(state, x, y)) {
    return ["ERR BOUNDS"];
  }
  if (state.findUnit(uid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (state.tileTaken(x, y)) {
    return ["ERR OCCUPIED"];
  }
  if (state.atCapacity()) {
    return ["ERR CAPACITY"];
  }
  const rifle = RIFLES[idx];
  if (state.credits < rifle.cost) {
    return ["ERR CREDITS"];
  }
  state.credits -= rifle.cost;
  state.units.push({
    id: uid,
    x: x,
    y: y,
    rifleIdx: idx,
    power: rifle.power,
    reach: rifle.range,
    acc: rifle.acc,
    level: 1,
    kills: 0,
    shots: 0,
    hits: 0,
    seed: state.units.length + 1,
  });
  return [`OK DEPLOY ${uid} RIFLE=${rifle.name} POWER=${rifle.power} RANGE=${rifle.range} CREDITS=${state.credits}`];
}

function cmdUpgrade(state, args) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const unit = state.findUnit(args[0]);
  if (unit === null) {
    return ["ERR NO_UNIT"];
  }
  if (unit.level >= MAX_LEVEL) {
    return ["ERR MAX_LEVEL"];
  }
  const cost = 50 + 40 * unit.level;
  if (state.credits < cost) {
    return ["ERR CREDITS"];
  }
  state.credits -= cost;
  unit.level += 1;
  unit.power += 1;
  return [`OK UPGRADE ${unit.id} POWER=${unit.power} LEVEL=${unit.level} CREDITS=${state.credits}`];
}

function cmdRetire(state, args) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const unit = state.findUnit(args[0]);
  if (unit === null) {
    return ["ERR NO_UNIT"];
  }
  const kept = [];
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].id !== unit.id) {
      kept.push(state.units[i]);
    }
  }
  state.units = kept;
  return [`OK RETIRE ${unit.id} UNITS=${state.units.length} CREDITS=${state.credits}`];
}

function spawnEnemy(state) {
  if (state.enemies.length >= MAX_ENEMIES) {
    return;
  }
  const s = state.spawnIndex;
  state.spawnIndex = s + 1;
  const side = s % 4;
  let x = 0;
  let y = 0;
  if (side === 0) {
    x = state.w - 1;
    y = (s * 7 + 3) % state.h;
  } else if (side === 1) {
    x = (s * 5 + 1) % state.w;
    y = state.h - 1;
  } else if (side === 2) {
    x = 0;
    y = (s * 7 + 3) % state.h;
  } else {
    x = (s * 5 + 1) % state.w;
    y = 0;
  }
  let hp = 1 + Math.floor(s / 10);
  if (hp > 6) {
    hp = 6;
  }
  state.enemies.push({ id: state.nextEnemy, x: x, y: y, hp: hp, maxHp: hp });
  state.nextEnemy += 1;
}

function resolveFire(state) {
  let totalKills = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    const target = selectTarget(state, unit);
    if (target === null) {
      continue;
    }
    unit.shots += 1;
    state.shots += 1;
    const roll = (state.tick * 37 + unit.seed * 101 + target.id * 13 + unit.shots * 7) % 10000;
    if (roll < unit.acc) {
      unit.hits += 1;
      state.hits += 1;
      target.hp -= unit.power;
      if (target.hp <= 0) {
        unit.kills += 1;
        state.kills += 1;
        totalKills += 1;
        state.credits += 5 + target.maxHp * 2;
        const alive = [];
        for (let j = 0; j < state.enemies.length; j += 1) {
          if (state.enemies[j].id !== target.id) {
            alive.push(state.enemies[j]);
          }
        }
        state.enemies = alive;
      }
    }
  }
  return totalKills;
}

function advanceEnemies(state) {
  let leaks = 0;
  const remain = [];
  for (let i = 0; i < state.enemies.length; i += 1) {
    const enemy = state.enemies[i];
    if (enemy.x > 0) {
      enemy.x -= 1;
    } else if (enemy.y > 0) {
      enemy.y -= 1;
    }
    if (enemy.x === 0 && enemy.y === 0) {
      leaks += 1;
      state.baseHp -= enemy.hp;
      if (state.baseHp < 0) {
        state.baseHp = 0;
      }
    } else {
      remain.push(enemy);
    }
  }
  state.enemies = remain;
  state.leaks += leaks;
  return leaks;
}

function cmdStep(state, args) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const n = parseInteger(args[0]);
  if (n === null) {
    return ["ERR ARG"];
  }
  if (n < 1 || n > 50) {
    return ["ERR ARG"];
  }
  if (state.baseHp <= 0) {
    return ["ERR BASE_DESTROYED"];
  }
  let kills = 0;
  let leaks = 0;
  for (let i = 0; i < n; i += 1) {
    state.tick += 1;
    spawnEnemy(state);
    kills += resolveFire(state);
    leaks += advanceEnemies(state);
    if (state.baseHp <= 0) {
      break;
    }
  }
  return [
    `OK STEP TICK=${state.tick} KILLS=${kills} LEAKS=${leaks} BASE=${state.baseHp} ` +
      `CREDITS=${state.credits} ALIVE=${state.enemies.length}`,
  ];
}

module.exports = { cmdInit, cmdDeploy, cmdUpgrade, cmdRetire, cmdStep, spawnEnemy, advanceEnemies };
