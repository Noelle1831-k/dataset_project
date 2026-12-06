"use strict";

// Filtering, prefix scans and deterministic listing order.

const parser = require("./parser");

function matches(item, selector) {
  if (selector === "*") {
    return true;
  }
  return parser.startsWith(item.symptom, selector);
}

function collect(ctx, selector) {
  const found = [];
  const records = ctx.store.records;
  let index = 0;
  while (index < records.length) {
    const item = records[index];
    if (matches(item, selector)) {
      found.push(item);
    }
    index += 1;
  }
  return found;
}

function compareListing(left, right) {
  if (left.severity !== right.severity) {
    return right.severity - left.severity;
  }
  if (left.duration !== right.duration) {
    return right.duration - left.duration;
  }
  return left.id - right.id;
}

function sortListing(items) {
  return items.slice().sort(compareListing);
}

function formatRow(item) {
  return "R " + String(item.id) + " " + String(item.day) + " " +
    item.symptom + " " + String(item.severity) + " " + String(item.duration);
}

function handleList(ctx, toks) {
  const selector = toks[1];
  if (!parser.isSelector(selector)) {
    return ["ERR BAD_SYMPTOM"];
  }
  const rows = sortListing(collect(ctx, selector));
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    out.push(formatRow(rows[i]));
  }
  out.push("END " + String(rows.length));
  return out;
}

function countSymptoms(ctx) {
  const names = [];
  for (const item of ctx.store.records) {
    if (names.indexOf(item.symptom) < 0) {
      names.push(item.symptom);
    }
  }
  return names.length;
}

module.exports = { matches, collect, compareListing, sortListing, handleList, countSymptoms };
