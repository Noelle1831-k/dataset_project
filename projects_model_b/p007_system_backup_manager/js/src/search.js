"use strict";

const { LexError, checkKeys, decodeBounded } = require("./lexer");
const { SIZE_MAX } = require("./domain");

const FILTER_KEYS = ["mode", "min", "max", "target", "sort", "dir", "topk"];
const SORT_FIELDS = ["id", "size", "ratio"];
const DIRECTIONS = ["asc", "desc"];
const TOPK_MAX = 100000000;

function parseFilter(rawArgs) {
  checkKeys(rawArgs, FILTER_KEYS);
  let mode = "ALL";
  if (rawArgs.mode !== undefined) {
    mode = rawArgs.mode.toUpperCase();
    if (mode !== "ALL" && mode !== "FULL" && mode !== "INCR") {
      throw new LexError("BAD_ARG");
    }
  }
  let low = 0;
  let high = SIZE_MAX;
  if (rawArgs.min !== undefined) {
    low = decodeBounded(rawArgs.min, 0, SIZE_MAX);
  }
  if (rawArgs.max !== undefined) {
    high = decodeBounded(rawArgs.max, 0, SIZE_MAX);
  }
  if (low > high) {
    throw new LexError("RANGE");
  }
  const sort = (rawArgs.sort !== undefined ? rawArgs.sort : "id").toLowerCase();
  if (!SORT_FIELDS.includes(sort)) {
    throw new LexError("BAD_SORT");
  }
  const direction = (rawArgs.dir !== undefined ? rawArgs.dir : "asc").toLowerCase();
  if (!DIRECTIONS.includes(direction)) {
    throw new LexError("BAD_ARG");
  }
  let topk;
  if (rawArgs.topk !== undefined) {
    topk = decodeBounded(rawArgs.topk, 0, TOPK_MAX);
  }
  return {
    mode,
    min: low,
    max: high,
    target: rawArgs.target,
    sort,
    dir: direction,
    topk,
  };
}

function matches(archive, criteria) {
  if (criteria.mode !== "ALL" && archive.mode !== criteria.mode) {
    return false;
  }
  if (archive.size < criteria.min || archive.size > criteria.max) {
    return false;
  }
  if (criteria.target !== undefined && !archive.target.includes(criteria.target)) {
    return false;
  }
  return true;
}

function primary(archive, field) {
  if (field === "size") {
    return archive.size;
  }
  if (field === "ratio") {
    return archive.ratio;
  }
  return archive.ident;
}

function compareIdent(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function orderRows(rows, field, direction) {
  const sign = direction === "desc" ? -1 : 1;
  return rows.sort((left, right) => {
    const a = primary(left, field);
    const b = primary(right, field);
    if (a < b) {
      return -1 * sign;
    }
    if (a > b) {
      return 1 * sign;
    }
    return compareIdent(left.ident, right.ident);
  });
}

function selectRows(items, criteria) {
  let rows = items.filter((archive) => matches(archive, criteria));
  rows = orderRows(rows, criteria.sort, criteria.dir);
  if (criteria.topk !== undefined) {
    rows = rows.slice(0, criteria.topk);
  }
  return rows;
}

module.exports = { parseFilter, selectRows, orderRows, FILTER_KEYS };
