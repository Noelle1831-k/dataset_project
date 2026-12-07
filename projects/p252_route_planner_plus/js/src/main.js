"use strict";

const fs = require("fs");
const { RouteStore } = require("./store");
const { History, undoCommand } = require("./history");
const { addRoute, updateRoute, deleteRoute } = require("./mutations");
const { modeOk, parseBounded } = require("./parser");
const { selectRoutes, formatRoute } = require("./query");
const { topRoutes, computeScore } = require("./ranking");
const { statsLine } = require("./analytics");

function dispatch(store, undo, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "ADDROUTE") {
    const [, message] = addRoute(store, undo, args);
    return [message];
  }
  if (command === "UPDROUTE") {
    const [, message] = updateRoute(store, undo, args);
    return [message];
  }
  if (command === "DELROUTE") {
    const [, message] = deleteRoute(store, undo, args);
    return [message];
  }
  if (command === "LIST") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const mode = args[0].toUpperCase();
    if (!modeOk(mode)) {
      return ["ERR MODE"];
    }
    const [ok, limit, code] = parseBounded(args[1], 0, 1000000000);
    if (!ok) {
      return ["ERR " + code];
    }
    return selectRoutes(store, mode, limit).map((route) => formatRoute(route));
  }
  if (command === "RANK") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const mode = args[0].toUpperCase();
    if (!modeOk(mode)) {
      return ["ERR MODE"];
    }
    const [ok, limit, code] = parseBounded(args[1], 1, 100);
    if (!ok) {
      return ["ERR " + code];
    }
    const lines = [];
    const chosen = topRoutes(store, mode, limit);
    for (let index = 0; index < chosen.length; index += 1) {
      const route = chosen[index];
      lines.push("RANK " + (index + 1) + " " + route.id + " " + computeScore(route));
    }
    return lines;
  }
  if (command === "STATS") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const mode = args[0].toUpperCase();
    if (!modeOk(mode)) {
      return ["ERR MODE"];
    }
    return [statsLine(store, mode)];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    const [, message] = undoCommand(undo, store);
    return [message];
  }
  return ["ERR CMD"];
}

function main() {
  const store = new RouteStore();
  const undo = new History();
  const data = fs.readFileSync(0, "utf8");
  for (const raw of data.split("\n")) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(store, undo, tokens);
    for (const output of result) {
      console.log(output);
    }
  }
  return 0;
}

main();
