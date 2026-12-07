"use strict";

const { parseIntStrict, parseTeam, rejectKeys } = require("./lexer");

function parseClaimed(text) {
  if (text === "0") {
    return 0;
  }
  if (text === "1") {
    return 1;
  }
  return null;
}

function filterUnits(engine, pairs) {
  if (!engine.world.ready) {
    return { err: "INIT", lines: [] };
  }
  const err = rejectKeys(pairs, ["team", "min_power", "max_power", "claimed"]);
  if (err) {
    return { err, lines: [] };
  }
  let team = null;
  if (pairs.team !== undefined) {
    team = parseTeam(pairs.team);
    if (team === null) {
      return { err: "ARG", lines: [] };
    }
  }
  const low = parseIntStrict(pairs.min_power === undefined ? "0" : pairs.min_power, 0, 10000);
  const high = parseIntStrict(pairs.max_power === undefined ? "10000" : pairs.max_power, 0, 10000);
  let claimed = null;
  if (pairs.claimed !== undefined) {
    claimed = parseClaimed(pairs.claimed);
    if (claimed === null) {
      return { err: "ARG", lines: [] };
    }
  }
  if (low === null || high === null || low > high) {
    return { err: "ARG", lines: [] };
  }
  const matches = engine.registry.ordered().filter((unit) => {
    if (team !== null && unit.team !== team) {
      return false;
    }
    if (unit.power < low || unit.power > high) {
      return false;
    }
    if (claimed !== null && unit.claimed !== claimed) {
      return false;
    }
    return true;
  });
  const lines = [`FILTER ${matches.length}`];
  for (const unit of matches) {
    lines.push(`MATCH ${unit.uid} ${unit.team} ${unit.r} ${unit.c} ${unit.power} ${unit.claimed} ${engine.scoreOf(unit)}`);
  }
  return { err: null, lines };
}

function rankUnits(engine, pairs) {
  if (!engine.world.ready) {
    return { err: "INIT", lines: [] };
  }
  const err = rejectKeys(pairs, ["k"]);
  if (err) {
    return { err, lines: [] };
  }
  const k = parseIntStrict(pairs.k === undefined ? "3" : pairs.k, 1, 20);
  if (k === null) {
    return { err: "ARG", lines: [] };
  }
  const units = engine.registry.ordered();
  units.sort((left, right) => {
    const scoreDelta = engine.scoreOf(right) - engine.scoreOf(left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    const powerDelta = right.power - left.power;
    if (powerDelta !== 0) {
      return powerDelta;
    }
    return left.uid < right.uid ? -1 : (left.uid > right.uid ? 1 : 0);
  });
  const taken = units.slice(0, k);
  const lines = [`RANK ${taken.length}`];
  taken.forEach((unit, index) => {
    lines.push(`RANK ${index + 1} ${unit.uid} ${engine.scoreOf(unit)} ${unit.team}`);
  });
  return { err: null, lines };
}

module.exports = { filterUnits, rankUnits };
