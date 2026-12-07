"use strict";

const lexer = require("./lexer");

function createFilterSpec() {
  return {
    player: null,
    minimum: 0,
    maximum: 1000000,
    descending: false,
    limit: 100,
  };
}

function validateFor(spec, players) {
  if (spec.player !== null && !(spec.player >= 1 && spec.player <= players)) {
    return false;
  }
  if (spec.minimum > spec.maximum) {
    return false;
  }
  return spec.limit >= 1 && spec.limit <= 1000;
}

function parseFilter(tokens) {
  const split = lexer.splitPairs(tokens, new Set(["player", "min", "max", "order", "limit"]));
  if (split.error) {
    return { spec: null, error: split.error };
  }
  const spec = createFilterSpec();
  for (const [key, raw] of Object.entries(split.pairs)) {
    if (key === "order") {
      if (raw !== "asc" && raw !== "desc") {
        return { spec: null, error: "ARG" };
      }
      spec.descending = raw === "desc";
      continue;
    }
    const number = lexer.decodeInt(raw);
    if (number === undefined) {
      return { spec: null, error: "ARG" };
    }
    if (key === "player") {
      spec.player = number;
    } else if (key === "min") {
      spec.minimum = number;
    } else if (key === "max") {
      spec.maximum = number;
    } else {
      spec.limit = number;
    }
  }
  return { spec, error: null };
}

function matches(record, spec) {
  if (spec.player !== null && record.player !== spec.player) {
    return false;
  }
  return record.total >= spec.minimum && record.total <= spec.maximum;
}

function ordered(records, descending) {
  return records.slice().sort((left, right) => {
    if (left.total !== right.total) {
      return descending ? right.total - left.total : left.total - right.total;
    }
    return left.seq - right.seq;
  });
}

function select(records, spec) {
  const candidates = records.filter((record) => matches(record, spec));
  return ordered(candidates, spec.descending).slice(0, spec.limit);
}

function renderSelection(rows) {
  const lines = ["OK FILTER count=" + rows.length];
  for (const row of rows) {
    lines.push("ROW seq=" + row.seq + " player=" + row.player + " round=" + row.round +
      " dice=" + row.dice.join(",") + " total=" + row.total);
  }
  return lines;
}

module.exports = { matches, ordered, parseFilter, renderSelection, select, validateFor };
