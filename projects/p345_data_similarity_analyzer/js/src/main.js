"use strict";

const fs = require("fs");
const { isValidId, parseMetric, splitLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { doAdd, doDel, doMerge } = require("./mutations");
const { doGet, doList } = require("./query");
const { doNear } = require("./ranking");
const { simScore, buildStats } = require("./analytics");

function handleSim(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const leftId = args[0];
  const rightId = args[1];
  if (!isValidId(leftId) || !isValidId(rightId)) {
    return ["ERR ARG"];
  }
  const metric = parseMetric(args[2]);
  if (metric === null) {
    return ["ERR ARG"];
  }
  const left = store.get(leftId);
  const right = store.get(rightId);
  if (left === undefined || right === undefined) {
    return ["ERR NOENT"];
  }
  const score = simScore(left, right, metric);
  return ["SIM " + metric + " " + leftId + " " + rightId + " " + score];
}

function handle(store, history, words) {
  const verb = words[0];
  const args = words.slice(1);
  if (verb === "ADD") {
    return doAdd(store, history, args);
  } else if (verb === "DEL") {
    return doDel(store, history, args);
  } else if (verb === "GET") {
    return doGet(store, args);
  } else if (verb === "LIST") {
    return doList(store, args);
  } else if (verb === "MERGE") {
    return doMerge(store, history, args);
  } else if (verb === "SIM") {
    return handleSim(store, args);
  } else if (verb === "NEAR") {
    return doNear(store, args);
  } else if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return history.undo(store);
  } else if (verb === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return buildStats(store);
  }
  return ["ERR UNKNOWN"];
}

function run(input) {
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = input.split("\n");
  for (const line of lines) {
    const words = splitLine(line);
    if (words.length === 0) {
      continue;
    }
    if (words[0] === "QUIT") {
      break;
    }
    for (const text of handle(store, history, words)) {
      output.push(text);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
process.exitCode = run(input);
