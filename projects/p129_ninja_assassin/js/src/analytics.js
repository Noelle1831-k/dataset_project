"use strict";

const { aliveTargets, deadTargets, targetValue } = require("./store");

function sumValue(mission) {
  let total = 0;
  const rows = aliveTargets(mission);
  for (let i = 0; i < rows.length; i += 1) {
    total += targetValue(mission, rows[i]);
  }
  return total;
}

function sumArmor(mission) {
  let total = 0;
  const rows = aliveTargets(mission);
  for (let i = 0; i < rows.length; i += 1) {
    total += rows[i].armor;
  }
  return total;
}

function meanValue(mission, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(sumValue(mission) / count);
}

function medianPri(mission, count) {
  if (count <= 0) {
    return 0;
  }
  const pris = aliveTargets(mission)
    .map((t) => t.pri)
    .sort((a, b) => a - b);
  return pris[Math.floor((count - 1) / 2)];
}

function statsLine(mission) {
  const alive = aliveTargets(mission);
  const dead = deadTargets(mission);
  const count = alive.length;
  return `OK STATS tiles=${mission.tiles} pos=${mission.pos} energy=${mission.energy} noise=${mission.noise} alive=${count} dead=${dead.length} kills=${mission.kills} combo=${mission.combo} score=${mission.score} avg=${meanValue(mission, count)} median=${medianPri(mission, count)} armor=${sumArmor(mission)}`;
}

function stateLine(mission) {
  return `OK STATE tiles=${mission.tiles} pos=${mission.pos} energy=${mission.energy} noise=${mission.noise} combo=${mission.combo} kills=${mission.kills} score=${mission.score} alive=${aliveTargets(mission).length} dead=${deadTargets(mission).length}`;
}

module.exports = {
  sumValue,
  sumArmor,
  meanValue,
  medianPri,
  statsLine,
  stateLine,
};
