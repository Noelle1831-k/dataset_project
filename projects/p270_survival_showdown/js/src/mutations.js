"use strict";

const { CmdError, parseId, parseInteger, parseKind, requireArity } = require("./parser");
const { AMMO_CAP, MAX_ENEMIES, Enemy } = require("./store");

const WEAPONS = {
  PISTOL: { damage: 7, cost: 1, reach: 4 },
  RIFLE: { damage: 16, cost: 2, reach: 9 },
  CANNON: { damage: 34, cost: 4, reach: 14 },
};

function guardInit(state) {
  if (!state.initialized) {
    throw new CmdError("NO_INIT");
  }
}

function guardAlive(state) {
  guardInit(state);
  if (!state.alive) {
    throw new CmdError("DEAD");
  }
}

function cmdInit(state, args) {
  requireArity(args, 4);
  const radius = parseInteger(args[0], 1, 100000);
  const interval = parseInteger(args[1], 1, 1000);
  const amount = parseInteger(args[2], 1, 1000);
  const playerHp = parseInteger(args[3], 1, 100000);
  state.reset(radius, interval, amount, playerHp);
  return ["OK INIT radius=" + radius];
}

function cmdSpawn(state, args) {
  guardAlive(state);
  requireArity(args, 6);
  const eid = parseId(args[0]);
  const kind = parseKind(args[1]);
  const hp = parseInteger(args[2], 1, 10000);
  const bounty = parseInteger(args[3], 0, 100000);
  const dist = parseInteger(args[4], 1, 100000);
  const speed = parseInteger(args[5], 1, 10);
  if (state.find(eid) !== undefined) {
    throw new CmdError("DUP_ID");
  }
  if (state.count() >= MAX_ENEMIES) {
    throw new CmdError("CAP");
  }
  if (dist > state.arena) {
    throw new CmdError("RANGE");
  }
  state.add(new Enemy(eid, kind, hp, bounty, dist, speed));
  return ["OK SPAWN " + eid];
}

function cmdAttack(state, args) {
  guardAlive(state);
  requireArity(args, 2);
  const eid = parseId(args[0]);
  const name = args[1];
  if (!Object.prototype.hasOwnProperty.call(WEAPONS, name)) {
    throw new CmdError("WEAPON");
  }
  const target = state.find(eid);
  if (target === undefined) {
    throw new CmdError("NO_TARGET");
  }
  const weapon = WEAPONS[name];
  if (state.ammo < weapon.cost) {
    throw new CmdError("AMMO");
  }
  if (target.dist > weapon.reach) {
    throw new CmdError("OUT_OF_RANGE");
  }
  state.ammo -= weapon.cost;
  state.shots += 1;
  state.hits += 1;
  target.hp -= weapon.damage + state.combo * 2;
  if (target.hp > 0) {
    state.combo = 0;
    return ["HIT " + eid + " hp=" + target.hp + " combo=" + state.combo];
  }
  const bonus = Math.floor((target.bounty * (10 + state.combo)) / 10);
  state.score += bonus;
  state.kills += 1;
  state.combo += 1;
  if (state.combo > 10) {
    state.combo = 10;
  }
  if (state.combo > state.bestCombo) {
    state.bestCombo = state.combo;
  }
  state.drop(eid);
  return ["KILL " + eid + " score=" + state.score + " combo=" + state.combo];
}

function cmdTick(state, args) {
  guardAlive(state);
  requireArity(args, 1);
  const n = parseInteger(args[0], 1, 1000, "TICK");
  let swept = 0;
  for (let step = 0; step < n; step += 1) {
    state.tick += 1;
    state.ammo = Math.min(AMMO_CAP, state.ammo + 3);
    for (const enemy of state.enemies) {
      const moved = enemy.dist - enemy.speed;
      enemy.dist = moved > 0 ? moved : 0;
    }
    const ordered = state.enemies.slice().sort((left, right) => {
      if (left.eid < right.eid) {
        return -1;
      }
      return left.eid > right.eid ? 1 : 0;
    });
    for (const enemy of ordered) {
      if (enemy.dist === 0) {
        state.hp -= enemy.bite();
      }
    }
    if (state.hp <= 0) {
      state.hp = 0;
      state.alive = false;
      return ["DIED tick=" + state.tick + " score=" + state.score + " kills=" + state.kills];
    }
    if (state.tick % state.shrinkInterval === 0) {
      state.arena -= state.shrinkAmount;
      if (state.arena < 1) {
        state.arena = 1;
      }
      const kept = [];
      for (const enemy of state.enemies) {
        if (enemy.dist > state.arena) {
          swept += 1;
        } else {
          kept.push(enemy);
        }
      }
      state.enemies = kept;
    }
  }
  return [
    "TICK tick=" + state.tick + " arena=" + state.arena + " hp=" + state.hp +
      " ammo=" + state.ammo + " swept=" + swept + " score=" + state.score,
  ];
}

function isMutating(verb) {
  return ["SPAWN", "ATTACK", "TICK"].includes(verb);
}

module.exports = { WEAPONS, guardInit, guardAlive, cmdInit, cmdSpawn, cmdAttack, cmdTick, isMutating };
