"use strict";

function makeTarget(tid, pos, pri, armor) {
  return { tid, pos, pri, armor, alive: true };
}

function createMission(tiles, energy) {
  return {
    tiles,
    maxEnergy: energy,
    energy,
    pos: 0,
    noise: 0,
    combo: 0,
    kills: 0,
    score: 0,
    targets: [],
    index: new Map(),
  };
}

function findTarget(mission, tid) {
  if (mission.index.has(tid)) {
    return mission.index.get(tid);
  }
  return null;
}

function addTarget(mission, target) {
  mission.targets.push(target);
  mission.index.set(target.tid, target);
}

function aliveTargets(mission) {
  const rows = [];
  for (let i = 0; i < mission.targets.length; i += 1) {
    if (mission.targets[i].alive) {
      rows.push(mission.targets[i]);
    }
  }
  return rows;
}

function deadTargets(mission) {
  const rows = [];
  for (let i = 0; i < mission.targets.length; i += 1) {
    if (!mission.targets[i].alive) {
      rows.push(mission.targets[i]);
    }
  }
  return rows;
}

function targetValue(mission, target) {
  return target.pri * 100 + target.armor * 2 + (mission.tiles - target.pos);
}

function snapshot(mission) {
  const rows = [];
  for (let i = 0; i < mission.targets.length; i += 1) {
    const t = mission.targets[i];
    rows.push([t.tid, t.pos, t.pri, t.armor, t.alive]);
  }
  return {
    energy: mission.energy,
    pos: mission.pos,
    noise: mission.noise,
    combo: mission.combo,
    kills: mission.kills,
    score: mission.score,
    rows,
  };
}

function restore(mission, snap) {
  mission.energy = snap.energy;
  mission.pos = snap.pos;
  mission.noise = snap.noise;
  mission.combo = snap.combo;
  mission.kills = snap.kills;
  mission.score = snap.score;
  mission.targets = [];
  mission.index = new Map();
  for (let i = 0; i < snap.rows.length; i += 1) {
    const row = snap.rows[i];
    const t = makeTarget(row[0], row[1], row[2], row[3]);
    t.alive = row[4];
    addTarget(mission, t);
  }
}

module.exports = {
  makeTarget,
  createMission,
  findTarget,
  addTarget,
  aliveTargets,
  deadTargets,
  targetValue,
  snapshot,
  restore,
};
