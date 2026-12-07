"use strict";

const { parsePayload } = require("./parser");

function formatRule(rule) {
  return rule.rid + ":" + rule.name + ":" + rule.sev + ":" +
    rule.cat + ":" + rule.hits + ":" + rule.en;
}

function listRules(store) {
  const rows = store.ordered();
  const parts = ["LIST", String(rows.length)];
  for (const rule of rows) {
    parts.push(formatRule(rule));
  }
  return parts.join(" ");
}

function matchRules(store, cat, hits) {
  const matched = [];
  for (const rule of store.ordered()) {
    if (!rule.en) {
      continue;
    }
    if (rule.cat !== cat) {
      continue;
    }
    if (hits < rule.hits) {
      continue;
    }
    matched.push(rule);
  }
  return matched;
}

function scan(store, payloadText) {
  const parsed = parsePayload(payloadText.trim());
  if (parsed === null) {
    return "ERR BAD_PAYLOAD";
  }
  const seen = new Set();
  const ids = [];
  for (const [cat, hits] of parsed) {
    for (const rule of matchRules(store, cat, hits)) {
      if (seen.has(rule.rid)) {
        continue;
      }
      seen.add(rule.rid);
      ids.push(rule.rid);
    }
  }
  let score = 0;
  for (const rid of ids) {
    score += store.get(rid).weight();
  }
  if (score > 10000) {
    score = 10000;
  }
  return "SCAN " + ids.length + " " + score;
}

function findByName(store, needle) {
  const hits = [];
  for (const rule of store.ordered()) {
    if (rule.name.indexOf(needle) >= 0) {
      hits.push(rule.rid);
    }
  }
  return hits;
}

module.exports = { formatRule, listRules, matchRules, scan, findByName };
