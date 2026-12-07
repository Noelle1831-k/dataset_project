"use strict";

const parser = require("./parser");
const store = require("./store");

function activeMatches(world, zone, minThreat) {
  const picked = [];
  for (const mon of world.roster) {
    if (mon.status !== store.STATUS_ACTIVE) {
      continue;
    }
    if (zone !== 0 && mon.zone !== zone) {
      continue;
    }
    if (mon.threat < minThreat) {
      continue;
    }
    picked.push(Object.assign({}, mon));
  }
  return picked;
}

function sortQueryRows(rows) {
  return rows.sort((left, right) => {
    if (left.threat !== right.threat) {
      return right.threat - left.threat;
    }
    if (left.hp !== right.hp) {
      return left.hp - right.hp;
    }
    return left.id - right.id;
  });
}

function handleQuery(world, tokens) {
  const args = parser.parseArgs(tokens, 2);
  if (args === null) {
    return parser.err("ARGS");
  }
  const zone = args[0];
  const minThreat = args[1];
  if (!parser.inRange(zone, 0, 9)) {
    return parser.err("RANGE");
  }
  if (!parser.inRange(minThreat, 0, 5)) {
    return parser.err("RANGE");
  }

  const rows = sortQueryRows(activeMatches(world, zone, minThreat));
  const lines = ["COUNT " + rows.length];
  for (const mon of rows) {
    lines.push(
      "M " + mon.id + " " + mon.zone + " " + mon.threat + " " + mon.hp + " " + mon.reward
    );
  }
  return lines;
}

function huntedRoster(world) {
  const picked = [];
  for (const mon of world.roster) {
    if (mon.status === store.STATUS_HUNTED) {
      picked.push(mon);
    }
  }
  return picked;
}

module.exports = { activeMatches, sortQueryRows, handleQuery, huntedRoster };
