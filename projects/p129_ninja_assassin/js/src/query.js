"use strict";

const { MAX_REACH } = require("./parser");
const { aliveTargets, deadTargets, targetValue } = require("./store");

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function corridorCompare(a, b) {
  if (a.pos !== b.pos) {
    return a.pos - b.pos;
  }
  return compareIds(a.tid, b.tid);
}

function sortByCorridor(rows) {
  return rows.slice().sort(corridorCompare);
}

function sortById(rows) {
  return rows.slice().sort((a, b) => compareIds(a.tid, b.tid));
}

function inReach(mission, target) {
  let dist = mission.pos - target.pos;
  if (dist < 0) {
    dist = -dist;
  }
  return dist <= MAX_REACH;
}

function listing(mission, rows) {
  const out = [`count=${rows.length}`];
  for (let i = 0; i < rows.length; i += 1) {
    const t = rows[i];
    out.push(`T ${t.tid} ${t.pos} ${t.pri} ${t.armor} ${targetValue(mission, t)}`);
  }
  return out;
}

function queryTargets(mission) {
  return listing(mission, sortByCorridor(aliveTargets(mission)));
}

function queryReach(mission) {
  const rows = aliveTargets(mission).filter((t) => inReach(mission, t));
  return listing(mission, sortByCorridor(rows));
}

function queryDead(mission) {
  return listing(mission, sortById(deadTargets(mission)));
}

function queryPos(mission) {
  return [`pos=${mission.pos}`];
}

function queryTiles(mission) {
  return [`tiles=${mission.tiles}`];
}

function dispatchQuery(mission, sub) {
  if (sub === "targets") {
    return queryTargets(mission);
  }
  if (sub === "reach") {
    return queryReach(mission);
  }
  if (sub === "dead") {
    return queryDead(mission);
  }
  if (sub === "pos") {
    return queryPos(mission);
  }
  if (sub === "tiles") {
    return queryTiles(mission);
  }
  return null;
}

module.exports = {
  compareIds,
  sortByCorridor,
  sortById,
  inReach,
  listing,
  queryTargets,
  queryReach,
  queryDead,
  queryPos,
  queryTiles,
  dispatchQuery,
};
