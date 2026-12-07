"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const ops = require("./ops");

const NUMERIC_FIELDS = ["tier", "spend", "risk", "perf"];
const TEXT_FIELDS = ["id", "name", "category"];
const OPERATORS = ["=", "==", "!=", "<", "<=", ">", ">="];
const SORT_KEYS = ["id", "name", "tier", "category", "spend", "perf", "risk", "status"];
const MAX_LIMIT = 500;

function cellValue(vendor, key) {
  if (key === "id") return vendor.vid;
  if (key === "name") return vendor.name;
  if (key === "category") return vendor.category;
  if (key === "tier") return vendor.tier;
  if (key === "spend") return vendor.spend;
  if (key === "perf") return vendor.perf();
  if (key === "risk") return vendor.risk();
  return domain.statusRank(vendor.status);
}

function compareValues(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function passes(vendor, field, op, target) {
  const actual = field === "status" ? vendor.status : cellValue(vendor, field);
  if (TEXT_FIELDS.indexOf(field) >= 0 || field === "status") {
    if (op === "=" || op === "==") return actual === target;
    if (op === "!=") return actual !== target;
    return false;
  }
  if (op === "=" || op === "==") return actual === target;
  if (op === "!=") return actual !== target;
  if (op === "<") return actual < target;
  if (op === "<=") return actual <= target;
  if (op === ">") return actual > target;
  if (op === ">=") return actual >= target;
  return false;
}

function sortRows(rows, key, descending) {
  rows.sort(function (left, right) {
    let cmp = compareValues(cellValue(left, key), cellValue(right, key));
    if (descending) cmp = -cmp;
    if (cmp !== 0) return cmp;
    if (left.vid < right.vid) return -1;
    if (left.vid > right.vid) return 1;
    return 0;
  });
  return rows;
}

function renderRow(vendor) {
  return "V id=" + vendor.vid + " name=" + vendor.name + " tier=" + vendor.tier
    + " category=" + vendor.category + " spend=" + vendor.spend + " perf=" + vendor.perf()
    + " risk=" + vendor.risk() + " status=" + vendor.status;
}

function handleFilter(reg, jrn, tok) {
  if (tok.pos.length !== 3) return ops.fail("SYNTAX", "filter needs field op value");
  const field = tok.pos[0];
  const op = tok.pos[1];
  const raw = tok.pos[2];
  if (NUMERIC_FIELDS.indexOf(field) < 0 && TEXT_FIELDS.indexOf(field) < 0 && field !== "status") {
    return ops.fail("ARG", "unknown filter field " + field);
  }
  if (OPERATORS.indexOf(op) < 0) return ops.fail("ARG", "unknown operator " + op);
  const allowed = ["sort", "dir", "limit"];
  const bad = ops.unknownFields(tok.kv, allowed);
  if (bad !== null) return ops.fail("ARG", "unknown option " + bad);
  let target = raw;
  if (NUMERIC_FIELDS.indexOf(field) >= 0) {
    let low = 0;
    let high = 100;
    if (field === "tier") {
      low = 1;
      high = 4;
    } else if (field === "spend") {
      high = 10000000;
    }
    const decoded = lexer.decodeInt(raw, low, high);
    if (!decoded.ok) return ops.fail("RANGE", "bad filter value");
    target = decoded.value;
  } else if (field === "status") {
    if (domain.ALL_STATUS.indexOf(raw) < 0) return ops.fail("ARG", "unknown status " + raw);
  } else if (field === "name") {
    if (!lexer.validCell(raw, domain.MAX_NAME)) return ops.fail("ARG", "invalid name");
  } else if (field === "category") {
    if (!lexer.validCell(raw, domain.MAX_CATEGORY)) return ops.fail("ARG", "invalid category");
  } else if (!lexer.validIdent(raw, 20)) {
    return ops.fail("ARG", "invalid id");
  }
  const sortKey = tok.kv.sort === undefined ? "id" : tok.kv.sort;
  if (SORT_KEYS.indexOf(sortKey) < 0) return ops.fail("ARG", "unknown sort key " + sortKey);
  const direction = tok.kv.dir === undefined ? "asc" : tok.kv.dir.toLowerCase();
  if (direction !== "asc" && direction !== "desc") {
    return ops.fail("ARG", "bad direction " + direction);
  }
  let limit = MAX_LIMIT;
  if (tok.kv.limit !== undefined) {
    const decoded = lexer.decodeInt(tok.kv.limit, 1, MAX_LIMIT);
    if (!decoded.ok) return ops.fail("RANGE", "limit out of range");
    limit = decoded.value;
  }
  const rows = [];
  const vendors = reg.ordered();
  for (let index = 0; index < vendors.length; index += 1) {
    if (passes(vendors[index], field, op, target)) rows.push(vendors[index]);
  }
  const matched = rows.length;
  sortRows(rows, sortKey, direction === "desc");
  const selected = rows.slice(0, limit);
  const lines = ["OK FILTER count=" + selected.length + " matched=" + matched];
  for (let index = 0; index < selected.length; index += 1) lines.push(renderRow(selected[index]));
  return lines;
}

module.exports = { cellValue, passes, sortRows, renderRow, handleFilter };
