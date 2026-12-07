"use strict";

const store = require("./store");
const parser = require("./parser");
const ranking = require("./ranking");

function commandQuery(args, state) {
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const limit = parser.parseInteger(args[0]);
  const maxDistance = parser.parseInteger(args[1]);
  const minPriority = parser.parseInteger(args[2]);
  if (limit === null || maxDistance === null || minPriority === null) {
    return ["ERR ARGS"];
  }
  if (!parser.within(limit, 1, 64) || !parser.within(maxDistance, 1, 1500)) {
    return ["ERR RANGE"];
  }
  if (!parser.within(minPriority, 1, 100)) {
    return ["ERR RANGE"];
  }
  const candidates = [];
  for (const target of state.targets) {
    if (target.status !== store.ACTIVE) {
      continue;
    }
    if (target.distance > maxDistance) {
      continue;
    }
    if (target.priority < minPriority) {
      continue;
    }
    candidates.push(target);
  }
  const selected = ranking.rankTargets(candidates, limit);
  const lines = [`RESULT ${selected.length}`];
  let position = 1;
  for (const target of selected) {
    lines.push(`RANK ${position} ${target.id} ${ranking.rankScore(target)}`);
    position += 1;
  }
  return lines;
}

module.exports = { commandQuery };
