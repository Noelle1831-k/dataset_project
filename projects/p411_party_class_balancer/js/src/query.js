"use strict";

const { validRole } = require("./parser");

function selectRole(items, role) {
  if (role === null) { return items.slice(); }
  return items.filter((rec) => rec.role === role);
}

function formatRecord(rec) {
  return "- " + rec.id + " " + rec.role + " " + rec.power + " " + rec.cost + " " + rec.synergy;
}

function listRecords(store, tokens) {
  let role = null;
  if (tokens.length === 1) { role = null; }
  else if (tokens.length === 2 && validRole(tokens[1])) { role = tokens[1]; }
  else { return tokens.length > 2 ? "ERR SYNTAX" : "ERR ROLE"; }
  const chosen = selectRole(store.ordered(), role);
  const lines = ["LIST " + chosen.length];
  for (const rec of chosen) { lines.push(formatRecord(rec)); }
  return lines.join("\n");
}

module.exports = { selectRole, formatRecord, listRecords };
