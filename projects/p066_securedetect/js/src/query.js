"use strict";

const { parseIntToken, validId, validType } = require("./parser");

function alertLine(alert) {
  return "ALERT " + alert.aid + " " + alert.atype + " " + alert.severity +
    " " + alert.src + " " + alert.score + " " + alert.status;
}

function compareRows(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.aid < right.aid) {
    return -1;
  }
  return left.aid > right.aid ? 1 : 0;
}

function applyShow(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const aid = args[0];
  if (!validId(aid)) {
    return ["ERR ID"];
  }
  const alert = store.get(aid);
  if (alert === undefined) {
    return ["ERR MISSING"];
  }
  return [alertLine(alert)];
}

function applyQuery(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const low = parseIntToken(args[0]);
  const high = parseIntToken(args[1]);
  if (low === null || high === null) {
    return ["ERR ARG"];
  }
  if (low < 1 || high > 5 || low > high) {
    return ["ERR RANGE"];
  }
  const wanted = args[2];
  if (wanted !== "ALL" && !validType(wanted)) {
    return ["ERR TYPE"];
  }
  const rows = [];
  for (const alert of store.sortedAlerts()) {
    if (alert.severity < low || alert.severity > high) {
      continue;
    }
    if (wanted !== "ALL" && alert.atype !== wanted) {
      continue;
    }
    rows.push(alert);
  }
  rows.sort(compareRows);
  const lines = ["QUERY " + rows.length];
  for (const alert of rows) {
    lines.push(alertLine(alert));
  }
  return lines;
}

module.exports = { alertLine, applyShow, applyQuery };
