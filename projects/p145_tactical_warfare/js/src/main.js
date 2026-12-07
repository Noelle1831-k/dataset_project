"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Battlefield, MAX_CAP } = require("./store");

function cmdInit(bf, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const width = parser.parseUInt(args[0]);
  const height = parser.parseUInt(args[1]);
  const cap = parser.parseUInt(args[2]);
  if (width === null || height === null || cap === null) {
    return ["ERR ARGS"];
  }
  if (width < 1 || width > 200 || height < 1 || height > 200) {
    return ["ERR RANGE"];
  }
  if (cap < 1 || cap > MAX_CAP) {
    return ["ERR RANGE"];
  }
  bf.reset(width, height, cap, true);
  hist.clear();
  return ["OK " + width + " " + height];
}

function applyMutation(bf, hist, result) {
  if (result.record !== null) {
    hist.push(result.record);
  }
  return [result.line];
}

function dispatch(bf, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    return cmdInit(bf, hist, args);
  }
  if (!bf.initialized) {
    return ["ERR NO_INIT"];
  }
  if (cmd === "RECRUIT") {
    return applyMutation(bf, hist, mutations.recruit(bf, args));
  }
  if (cmd === "MOVE") {
    return applyMutation(bf, hist, mutations.move(bf, args));
  }
  if (cmd === "ACT") {
    return applyMutation(bf, hist, mutations.act(bf, args));
  }
  if (cmd === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return [historyModule.undo(bf, hist)];
  }
  if (cmd === "QUERY") {
    return query.rangeScan(bf, args);
  }
  if (cmd === "RANK") {
    return ranking.rank(bf, args);
  }
  if (cmd === "STATS") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return analytics.stats(bf);
  }
  return ["ERR BAD_CMD"];
}

function run() {
  const bf = new Battlefield();
  const hist = new historyModule.History();
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  for (const raw of input.split("\n")) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = dispatch(bf, hist, tokens);
    for (const line of lines) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(run());
}

module.exports = { cmdInit, dispatch, run };
