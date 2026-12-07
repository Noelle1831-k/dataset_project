"use strict";

const { parseInteger } = require("./parser");

function textValue(record, field) {
  if (field === "name") {
    return record.name;
  }
  return record.city;
}

function scoreMatch(score, op, raw) {
  const missing = score < 0;
  if (raw === "_") {
    if (op === "=") {
      return missing;
    }
    if (op === "!=") {
      return !missing;
    }
    return false;
  }
  const target = parseInteger(raw);
  if (target === null || missing) {
    return false;
  }
  if (op === "=") {
    return score === target;
  }
  if (op === "!=") {
    return score !== target;
  }
  if (op === "<") {
    return score < target;
  }
  if (op === "<=") {
    return score <= target;
  }
  if (op === ">") {
    return score > target;
  }
  if (op === ">=") {
    return score >= target;
  }
  return false;
}

function textMatch(value, op, target) {
  const missing = value === "_";
  if (target === "_") {
    if (op === "=") {
      return missing;
    }
    if (op === "!=") {
      return !missing;
    }
    return false;
  }
  if (missing) {
    return false;
  }
  if (op === "=") {
    return value === target;
  }
  if (op === "!=") {
    return value !== target;
  }
  if (op === "~") {
    return value.includes(target);
  }
  return false;
}

function runQuery(store, field, op, target) {
  const rows = [];
  for (const record of store.all()) {
    if (field === "score") {
      if (scoreMatch(record.score, op, target)) {
        rows.push(record);
      }
    } else if (textMatch(textValue(record, field), op, target)) {
      rows.push(record);
    }
  }
  return rows;
}

module.exports = { textValue, scoreMatch, textMatch, runQuery };
