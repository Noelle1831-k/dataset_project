"use strict";

const ranking = require("./ranking");
const store = require("./store");

function listRows(state, bodyType, maxDist) {
  const rows = [];
  for (const bodyId of store.sortedIds(state)) {
    const body = state.bodies.get(bodyId);
    if (bodyType !== "ALL" && body.type !== bodyType) {
      continue;
    }
    if (maxDist !== null && body.dist > maxDist) {
      continue;
    }
    const score = ranking.scoreOf(body);
    rows.push(
      body.id + " " + body.name + " " + body.type + " " +
      body.dist + " " + body.radius + " " + body.moons + " " + score
    );
  }
  rows.push("END " + rows.length);
  return rows;
}

module.exports = { listRows };
