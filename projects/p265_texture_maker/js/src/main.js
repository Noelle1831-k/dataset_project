"use strict";

const fs = require("fs");
const parser = require("./parser");
const query = require("./query");
const analytics = require("./analytics");
const mutations = require("./mutations");
const ranking = require("./ranking");
const { History } = require("./history");

function dispatch(canvas, history, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "NEW") {
    return mutations.doNew(canvas, args, history);
  }
  if (command === "SET") {
    return { canvas: canvas, reply: mutations.doSet(canvas, history, args) };
  }
  if (command === "RECT") {
    return { canvas: canvas, reply: mutations.doRect(canvas, history, args) };
  }
  if (command === "NOISE") {
    return { canvas: canvas, reply: mutations.doNoise(canvas, history, args) };
  }
  if (command === "BLEND") {
    return { canvas: canvas, reply: mutations.doBlend(canvas, history, args) };
  }
  if (command === "UNDO") {
    const steps = parser.intArg(args, 0);
    if (steps === null) {
      return { canvas: canvas, reply: "ERR ARG" };
    }
    if (steps < 0 || steps > 100000) {
      return { canvas: canvas, reply: "ERR RANGE" };
    }
    if (canvas === null) {
      return { canvas: canvas, reply: "ERR NO_CANVAS" };
    }
    return { canvas: canvas, reply: "OK UNDO " + history.undo(canvas, steps) };
  }
  if (command === "STAT") {
    const resolved = query.resolveRegion(canvas, args);
    if (resolved.err !== null) {
      return { canvas: canvas, reply: resolved.err };
    }
    return { canvas: canvas, reply: analytics.regionReport(canvas, resolved.region) };
  }
  if (command === "RANK") {
    if (canvas === null) {
      return { canvas: canvas, reply: "ERR NO_CANVAS" };
    }
    const limit = parser.intArg(args, 0);
    if (limit === null) {
      return { canvas: canvas, reply: "ERR ARG" };
    }
    if (limit < 1 || limit > ranking.MAX_RANK) {
      return { canvas: canvas, reply: "ERR RANGE" };
    }
    return { canvas: canvas, reply: ranking.rankReport(canvas, limit) };
  }
  if (command === "STATS") {
    return { canvas: canvas, reply: analytics.statsReport(canvas) };
  }
  return { canvas: canvas, reply: "ERR UNKNOWN" };
}

function run(lines, out) {
  let canvas = null;
  const history = new History();
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i];
    if (parser.isBlank(line)) {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    let result;
    try {
      result = dispatch(canvas, history, tokens);
    } catch (error) {
      result = { canvas: canvas, reply: "ERR ARG" };
    }
    canvas = result.canvas;
    out.push(result.reply);
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = run(data.split("\n"), []);
  for (let i = 0; i < out.length; i += 1) {
    process.stdout.write(out[i] + "\n");
  }
}

main();
