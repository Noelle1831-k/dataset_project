"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const store = require("./store");

function score(province) {
  return province.troops * 10 + province.gold +
    store.scoreBonus(province.terrain);
}

function candidates(world, owner) {
  const rows = [];
  for (let i = 0; i < world.provinces.length; i += 1) {
    const province = world.provinces[i];
    if (owner !== undefined && province.owner !== owner) {
      continue;
    }
    rows.push(province);
  }
  return rows;
}

function rankProvinces(world, limit, owner) {
  const rows = candidates(world, owner);
  rows.sort((left, right) => {
    const gap = score(right) - score(left);
    if (gap !== 0) {
      return gap;
    }
    return left.id - right.id;
  });
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function rankCommand(world, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  const limit = parser.parsePositive(tokens[1]);
  if (limit === null) {
    return { ok: false, lines: ["ERR TROOPS"] };
  }
  let owner;
  if (tokens.length === 3) {
    owner = tokens[2];
    if (!parser.isIdent(owner)) {
      return { ok: false, lines: ["ERR OWNER"] };
    }
  }
  const rows = rankProvinces(world, limit, owner);
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(`RANK ${i + 1} ${rows[i].id} ${score(rows[i])}`);
  }
  lines.push(analytics.statsLine(world, owner));
  return { ok: true, lines: lines };
}

module.exports = { score, rankProvinces, rankCommand };
