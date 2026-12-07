"use strict";

const { parseId, parseInteger, parseZone, requireTokens } = require("./parser");

function formatState(s) {
  return "STATE " + s.sid + " " + s.char + " " + s.zone + " " + s.hp + " " +
    s.maxHp + " " + s.stam + " " + s.maxStam + " " + s.supply + " " +
    s.score + " " + s.status();
}

function cmdState(world, tokens) {
  requireTokens(tokens, 2);
  const sid = parseId(tokens[1]);
  const s = world.find(sid);
  return formatState(s);
}

function matches(s, zone, minimum) {
  if (s.zone !== zone) {
    return false;
  }
  if (s.score < minimum) {
    return false;
  }
  return true;
}

function scanZone(world, zone, minimum) {
  const found = [];
  for (const s of world.survivors) {
    if (matches(s, zone, minimum)) {
      found.push(s);
    }
  }
  found.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.sid < b.sid) {
      return -1;
    }
    if (a.sid > b.sid) {
      return 1;
    }
    return 0;
  });
  return found;
}

function cmdQuery(world, tokens) {
  requireTokens(tokens, 3);
  const zone = parseZone(tokens[1]);
  const minimum = parseInteger(tokens[2]);
  const rows = scanZone(world, zone, minimum);
  const lines = ["QUERY " + rows.length];
  for (const s of rows) {
    lines.push("Q " + s.sid + " " + s.zone + " " + s.hp + " " + s.score);
  }
  return lines.join("\n");
}

module.exports = { formatState, cmdState, matches, scanZone, cmdQuery };
