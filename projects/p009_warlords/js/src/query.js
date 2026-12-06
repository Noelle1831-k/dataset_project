"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function filterProvinces(world, owner, terrain) {
  const rows = [];
  for (let i = 0; i < world.provinces.length; i += 1) {
    const province = world.provinces[i];
    if (owner !== undefined && province.owner !== owner) {
      continue;
    }
    if (terrain !== undefined && province.terrain !== terrain) {
      continue;
    }
    rows.push(province);
  }
  rows.sort((left, right) => left.id - right.id);
  return rows;
}

function formatProvince(province) {
  return `PROV ${province.id} ${province.name} ${province.owner} ` +
    `${province.terrain} ${province.troops} ${province.gold} ` +
    `${ranking.score(province)}`;
}

function queryCommand(world, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return { ok: false, lines: ["ERR ARGS"] };
  }
  const owner = tokens[1];
  if (!parser.isIdent(owner)) {
    return { ok: false, lines: ["ERR OWNER"] };
  }
  let terrain;
  if (tokens.length === 3) {
    terrain = tokens[2];
    if (!parser.isTerrain(terrain)) {
      return { ok: false, lines: ["ERR TERRAIN"] };
    }
  }
  const rows = filterProvinces(world, owner, terrain);
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatProvince(rows[i]));
  }
  lines.push(`COUNT ${rows.length}`);
  return { ok: true, lines: lines };
}

function countByOwner(world, owner) {
  let total = 0;
  for (let i = 0; i < world.provinces.length; i += 1) {
    if (world.provinces[i].owner === owner) {
      total += 1;
    }
  }
  return total;
}

function strongestOwned(world, owner) {
  const rows = filterProvinces(world, owner, undefined);
  let best;
  for (let i = 0; i < rows.length; i += 1) {
    if (best === undefined || ranking.score(rows[i]) > ranking.score(best)) {
      best = rows[i];
    }
  }
  return best;
}

module.exports = {
  filterProvinces,
  formatProvince,
  queryCommand,
  countByOwner,
  strongestOwned,
};
