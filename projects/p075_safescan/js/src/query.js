"use strict";

// Read-only projections: single artifact reports and filtered listings.

const { parseBounded } = require("./parser");

const SCOPES = ["ALL", "FILE", "APP", "SYS"];

function formatShow(item) {
  return (
    "SHOW " + item.id + " KIND=" + item.kind + " SIZE=" + item.size +
    " HASH=" + item.hash + " SCORE=" + item.score + " STATUS=" + item.status +
    " TAMPERED=" + item.tampered + " ALERTS=" + item.alerts
  );
}

function cmdShow(tokens, store) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const idCheck = parseBounded(tokens[0], 1, 9999);
  if (idCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (idCheck.status === "range") {
    return "ERR ARG";
  }
  const item = store.get(idCheck.value);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  return formatShow(item);
}

function parseScope(token) {
  const scope = token.toUpperCase();
  let found = "";
  for (const known of SCOPES) {
    if (scope === known) {
      found = known;
    }
  }
  return found;
}

function matches(item, scope, minScore) {
  if (scope !== "ALL" && item.kind !== scope) {
    return false;
  }
  return item.score >= minScore;
}

function cmdList(tokens, store) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const scope = parseScope(tokens[0]);
  if (!scope) {
    return "ERR ARG";
  }
  const minCheck = parseBounded(tokens[1], 0, 100);
  if (minCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (minCheck.status === "range") {
    return "ERR RANGE";
  }
  const rows = [];
  for (const item of store.sortedItems()) {
    if (matches(item, scope, minCheck.value)) {
      rows.push(item);
    }
  }
  const lines = ["LIST " + rows.length];
  for (const item of rows) {
    lines.push("ITEM " + item.id + " " + item.kind + " " + item.score + " " + item.status);
  }
  return lines.join("\n");
}

module.exports = { formatShow, cmdShow, parseScope, matches, cmdList };
