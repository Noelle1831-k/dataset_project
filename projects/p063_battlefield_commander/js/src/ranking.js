"use strict";

const { parseInteger, fail } = require("./parser");
const { activeUnits, unitPower } = require("./store");

function rankUnits(state) {
  const ranked = [];
  for (const unit of activeUnits(state)) {
    ranked.push({ power: unitPower(unit), id: unit.id });
  }
  ranked.sort((left, right) => {
    if (left.power !== right.power) {
      return right.power - left.power;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return ranked;
}

function runTop(state, args) {
  if (!state.initialized) {
    return fail("E_STATE");
  }
  if (args.length !== 1) {
    return fail("E_ARGS");
  }
  const limit = parseInteger(args[0], 0, 100);
  if (limit === null) {
    return fail("E_ARGS");
  }
  const ranked = rankUnits(state);
  let count = ranked.length;
  if (limit < count) {
    count = limit;
  }
  const lines = ["TOP " + limit + " " + count];
  for (let index = 0; index < count; index += 1) {
    lines.push("RANK " + (index + 1) + " " + ranked[index].id + " " + ranked[index].power);
  }
  return lines.join("\n");
}

module.exports = { rankUnits, runTop };
