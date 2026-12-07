"use strict";

const parser = require("./parser");
const { STATUS_NAMES } = require("./store");

function matches(record, statusCode, minimumSeverity) {
  if (statusCode >= 0 && record.status !== statusCode) {
    return false;
  }
  return record.severity >= minimumSeverity;
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function listThreats(store, args) {
  if (!parser.exactArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  const [statusText, severityText] = args;
  let statusCode = -1;
  if (statusText !== "ALL") {
    statusCode = parser.parseStatus(statusText);
    if (statusCode < 0) {
      return ["ERR STATUS"];
    }
  }
  const minimumSeverity = parser.parseIntStrict(severityText, 1, 5);
  if (minimumSeverity === null) {
    return ["ERR SEV_RANGE"];
  }
  const selected = store.items.filter(
    (record) => matches(record, statusCode, minimumSeverity),
  );
  selected.sort(compareIds);
  const lines = ["LIST " + selected.length];
  for (const record of selected) {
    lines.push([
      record.id, record.severity, record.confidence,
      STATUS_NAMES[record.status], record.source,
    ].join(" "));
  }
  return lines;
}

function scanForStatus(store, wanted) {
  const found = [];
  for (const record of store.items) {
    if (record.status === wanted) {
      found.push(record);
    }
  }
  return found;
}

function firstAbove(store, threshold) {
  for (const record of store.items) {
    if (record.confidence > threshold) {
      return record;
    }
  }
  return undefined;
}

module.exports = { matches, listThreats, scanForStatus, firstAbove };
