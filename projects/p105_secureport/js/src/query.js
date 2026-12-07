"use strict";

const parser = require("./parser");
const store = require("./store");

function compareByPort(a, b) {
  if (a.port !== b.port) {
    return a.port - b.port;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function ordered(registry) {
  const items = store.allPorts(registry).slice();
  items.sort(compareByPort);
  return items;
}

function matches(item, action) {
  if (action === "ALL") {
    return true;
  }
  return item.action === action;
}

function formatRecord(item) {
  return item.id + " " + item.port + " " + item.proto + " " + item.action +
    " " + item.score + " " + item.hits + " " + item.denied;
}

function listPorts(registry, args) {
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let action = "ALL";
  if (args.length === 1) {
    action = args[0];
  }
  if (action !== "ALL" && !parser.validAction(action)) {
    return ["ERR ACTION"];
  }
  const rows = [];
  const items = ordered(registry);
  for (let index = 0; index < items.length; index += 1) {
    if (matches(items[index], action)) {
      rows.push(formatRecord(items[index]));
    }
  }
  return ["LIST " + rows.length].concat(rows);
}

function rangeScan(registry, args) {
  if (args.length < 2 || args.length > 3) {
    return ["ERR ARG"];
  }
  const low = parser.parseInteger(args[0]);
  const high = parser.parseInteger(args[1]);
  if (low === null || high === null) {
    return ["ERR INT"];
  }
  if (low < parser.PORT_MIN || high > parser.PORT_MAX || low > high) {
    return ["ERR RANGE"];
  }
  let action = "ALL";
  if (args.length === 3) {
    action = args[2];
    if (!parser.validAction(action)) {
      return ["ERR ACTION"];
    }
  }
  const rows = [];
  const items = ordered(registry);
  for (let index = 0; index < items.length; index += 1) {
    const item = items[index];
    if (item.port < low || item.port > high) {
      continue;
    }
    if (matches(item, action)) {
      rows.push(formatRecord(item));
    }
  }
  return ["SCAN " + rows.length].concat(rows);
}

module.exports = { compareByPort, ordered, matches, formatRecord, listPorts, rangeScan };
