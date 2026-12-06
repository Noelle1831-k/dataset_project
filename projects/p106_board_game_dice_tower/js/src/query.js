"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function formatRoll(roll) {
  const body = roll.faces.map((face) => String(face)).join(",");
  return "ROLL " + roll.id + " " + body + " TOTAL " + roll.total;
}

function cmdQuery(state, tokens) {
  const values = parser.parseArgs(tokens, 1);
  if (values === null) {
    return ["ERR BAD_ARGS"];
  }
  const roll = storeModule.findRoll(state, values[0]);
  if (roll === null) {
    return ["ERR NO_ROLL"];
  }
  return [formatRoll(roll)];
}

function cmdList(state, tokens) {
  const values = parser.parseArgs(tokens, 1);
  if (values === null) {
    return ["ERR BAD_ARGS"];
  }
  const threshold = values[0];
  const lines = [];
  let matched = 0;
  for (const roll of state.rolls) {
    if (roll.total < threshold) {
      continue;
    }
    const body = roll.faces.map((face) => String(face)).join(",");
    lines.push("ROW " + roll.id + " " + roll.total + " " + body);
    matched += 1;
  }
  lines.push("END " + matched);
  return lines;
}

module.exports = { formatRoll, cmdQuery, cmdList };
