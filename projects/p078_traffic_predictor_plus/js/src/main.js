"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

class Engine {
  constructor() {
    this.store = new store.Store();
    this.undo = new history.UndoStack();
  }

  predict(tokens) {
    if (!parser.checkArity(tokens, 3)) {
      return "ERR ARG";
    }
    const sid = tokens[1];
    if (!parser.validId(sid)) {
      return "ERR BADID";
    }
    const segment = this.store.get(sid);
    if (segment === undefined) {
      return "ERR NOID";
    }
    const hour = parser.parseBounded(tokens[2], 0, 23);
    if (hour === null) {
      return "ERR RANGE";
    }
    return "PRED " + sid + " " + query.predictScore(segment, hour);
  }

  route(tokens) {
    if (!parser.checkArity(tokens, 4)) {
      return "ERR ARG";
    }
    const source = tokens[1];
    const target = tokens[2];
    if (!parser.validId(source) || !parser.validId(target)) {
      return "ERR BADID";
    }
    const hour = parser.parseBounded(tokens[3], 0, 23);
    if (hour === null) {
      return "ERR RANGE";
    }
    const found = query.shortestPath(this.store, source, target, hour);
    if (found === null) {
      return "ROUTE NOPATH";
    }
    return "ROUTE " + found.cost + " " + found.hops + " " + found.path.join("-");
  }

  handle(tokens) {
    const command = tokens[0];
    if (command === "ADD") {
      return [mutations.cmdAdd(this.store, this.undo, tokens)];
    }
    if (command === "OBS") {
      return [mutations.cmdObs(this.store, this.undo, tokens)];
    }
    if (command === "INC") {
      return [mutations.cmdInc(this.store, this.undo, tokens)];
    }
    if (command === "PRED") {
      return [this.predict(tokens)];
    }
    if (command === "ROUTE") {
      return [this.route(tokens)];
    }
    if (command === "RANK") {
      if (!parser.checkArity(tokens, 3)) {
        return ["ERR ARG"];
      }
      const k = parser.parseBounded(tokens[1], 1, 1000);
      const hour = parser.parseBounded(tokens[2], 0, 23);
      if (k === null || hour === null) {
        return ["ERR RANGE"];
      }
      return ranking.formatRank(this.store, k, hour);
    }
    if (command === "STATS") {
      if (!parser.checkArity(tokens, 2)) {
        return ["ERR ARG"];
      }
      const hour = parser.parseBounded(tokens[1], 0, 23);
      if (hour === null) {
        return ["ERR RANGE"];
      }
      return [analytics.formatStats(this.store, hour)];
    }
    if (command === "UNDO") {
      if (!parser.checkArity(tokens, 1)) {
        return ["ERR ARG"];
      }
      const frame = this.undo.undo();
      if (frame === null) {
        return ["ERR STATE"];
      }
      this.store = history.restore(this.store, frame);
      return ["OK UNDO"];
    }
    return ["ERR PARSE"];
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const engine = new Engine();
  const output = [];
  for (const raw of text.split("\n")) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = engine.handle(tokens);
    for (const line of lines) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
