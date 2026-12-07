"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function dispatch(verb, args, st, hist) {
  if (verb === "TEAM") {
    return [mutations.applyTeam(st, hist, args)];
  }
  if (verb === "GAME") {
    return [mutations.applyGame(st, hist, args)];
  }
  if (verb === "UPDATE") {
    return [mutations.applyUpdate(st, hist, args)];
  }
  if (verb === "DEL") {
    return [mutations.applyDel(st, hist, args)];
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR USAGE"];
    }
    return [hist.undo(st)];
  }
  if (verb === "LIST") {
    return query.listGames(st, args);
  }
  if (verb === "STATS") {
    return analytics.cmdStats(st, args);
  }
  if (verb === "RANK") {
    return ranking.cmdRank(st, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const st = new storeModule.Store();
  const hist = new historyModule.History();
  const outputs = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parser.parseCommand(lines[i]);
    if (parsed.verb === null) {
      continue;
    }
    if (parsed.verb === "QUIT") {
      break;
    }
    const produced = dispatch(parsed.verb, parsed.args, st, hist);
    for (let k = 0; k < produced.length; k += 1) {
      if (produced[k]) {
        outputs.push(produced[k]);
      }
    }
  }
  return outputs;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const outputs = run(text);
  const blocks = [];
  for (let i = 0; i < outputs.length; i += 1) {
    blocks.push(outputs[i]);
  }
  process.stdout.write(blocks.length > 0 ? blocks.join("\n") + "\n" : "");
}

main();
