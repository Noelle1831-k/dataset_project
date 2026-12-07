"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function buildStore() {
  return new storeModule.Store();
}

function dispatch(song, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "TEMPO") {
    return mutations.tempo(song, args);
  } else if (command === "ADD") {
    return mutations.add(song, args);
  } else if (command === "SET") {
    return mutations.setStep(song, args);
  } else if (command === "DEL") {
    return mutations.removeStep(song, args);
  } else if (command === "MOVE") {
    return mutations.move(song, args);
  } else if (command === "TRANSPOSE") {
    return mutations.transpose(song, args);
  } else if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return history.undo(song);
  } else if (command === "LIST") {
    return query.listRange(song, args);
  } else if (command === "RANK") {
    return ranking.rank(song, args);
  } else if (command === "STATS") {
    return analytics.stats(song, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const song = buildStore();
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line.toUpperCase() === "QUIT") {
      break;
    }
    const outputs = dispatch(song, line);
    for (const out of outputs) {
      console.log(out);
    }
  }
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { buildStore, dispatch, run };
