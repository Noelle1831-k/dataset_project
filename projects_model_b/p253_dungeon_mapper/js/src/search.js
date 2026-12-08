"use strict";

const { tileLabel, tileScore, KINDS } = require("./domain");
const { decodeUint } = require("./lexer");
const { EngineError } = require("./ops");
const { compareIds } = require("./registry");

const SORT_KEYS = ["score", "value", "risk", "id"];

function decodeQuery(fields) {
  const kind = (fields.kind === undefined ? "all" : fields.kind).toLowerCase();
  if (kind !== "all" && !KINDS.includes(kind)) {
    throw new EngineError(`ERR KIND K=${kind}`);
  }
  const minimum = decodeUint(
    fields.min_value === undefined ? "0" : fields.min_value,
    "min_value", 0, 1000);
  const maximum = decodeUint(
    fields.max_risk === undefined ? "100" : fields.max_risk,
    "max_risk", 0, 100);
  const order = (fields.sort === undefined ? "score" : fields.sort).toLowerCase();
  if (!SORT_KEYS.includes(order)) {
    throw new EngineError("ERR ARG field=sort");
  }
  const limit = decodeUint(
    fields.top === undefined ? "10" : fields.top, "top", 1, 50);
  return { kind, minimum, maximum, order, limit };
}

function scoreOf(registry, tile) {
  return tileScore(tile, registry.degree(tile.tileId));
}

function selectTiles(registry, kind, minimum, maximum) {
  const selected = [];
  for (const tile of registry.allTiles()) {
    if (kind !== "all" && tile.kind !== kind) {
      continue;
    }
    if (tile.value < minimum || tile.risk > maximum) {
      continue;
    }
    selected.push(tile);
  }
  return selected;
}

function sortTiles(registry, tiles, order) {
  const ordered = tiles.slice();
  if (order === "id") {
    ordered.sort((one, two) => compareIds(one.tileId, two.tileId));
    return ordered;
  }
  ordered.sort((one, two) => {
    let left;
    let right;
    if (order === "value") {
      left = one.value;
      right = two.value;
    } else if (order === "risk") {
      left = one.risk;
      right = two.risk;
    } else {
      left = scoreOf(registry, one);
      right = scoreOf(registry, two);
    }
    if (left !== right) {
      return right - left;
    }
    return compareIds(one.tileId, two.tileId);
  });
  return ordered;
}

function query(registry, fields) {
  const options = decodeQuery(fields);
  const selected = selectTiles(
    registry, options.kind, options.minimum, options.maximum);
  const ordered = sortTiles(registry, selected, options.order);
  const shown = ordered.slice(0, options.limit);
  const lines = [`RESULT count=${selected.length} shown=${shown.length}`];
  for (const tile of shown) {
    lines.push(tileLabel(tile, registry.degree(tile.tileId)));
  }
  return lines;
}

module.exports = { SORT_KEYS, decodeQuery, scoreOf, selectTiles, sortTiles, query };
