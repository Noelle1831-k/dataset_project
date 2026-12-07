"use strict";

const fs = require("fs");
const parser = require("./parser");
const data = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function route(store, tokens) {
  const command = tokens[0];
  if (command === "ADD") {
    const record = parser.parseExercise(tokens);
    if (record === null) {
      return ["ERR INVALID"];
    }
    return [mutations.addExercise(store, record)];
  }
  if (command === "UPDATE") {
    if (tokens.length !== 5) {
      return ["ERR INVALID"];
    }
    const exerciseId = parser.parseInteger(tokens[1], 1, 1000000);
    const difficulty = parser.parseInteger(tokens[2], 1, 5);
    const reps = parser.parseInteger(tokens[3], 1, 500);
    const minutes = parser.parseInteger(tokens[4], 1, 120);
    if (exerciseId === null || difficulty === null ||
        reps === null || minutes === null) {
      return ["ERR INVALID"];
    }
    return [mutations.updateExercise(store, exerciseId, difficulty, reps, minutes)];
  }
  if (command === "DELETE") {
    if (tokens.length !== 2) {
      return ["ERR INVALID"];
    }
    const exerciseId = parser.parseInteger(tokens[1], 1, 1000000);
    if (exerciseId === null) {
      return ["ERR INVALID"];
    }
    return [mutations.deleteExercise(store, exerciseId)];
  }
  if (command === "PRESCRIBE") {
    if (tokens.length !== 4 || !parser.validWord(tokens[1])) {
      return ["ERR INVALID"];
    }
    const exerciseId = parser.parseInteger(tokens[2], 1, 1000000);
    const weekly = parser.parseInteger(tokens[3], 1, 21);
    if (exerciseId === null || weekly === null) {
      return ["ERR INVALID"];
    }
    return [mutations.prescribe(store, tokens[1], exerciseId, weekly)];
  }
  if (command === "LOG") {
    if (tokens.length !== 5 || !parser.validWord(tokens[1])) {
      return ["ERR INVALID"];
    }
    const exerciseId = parser.parseInteger(tokens[2], 1, 1000000);
    const reps = parser.parseInteger(tokens[3], 0, 1000);
    const minutes = parser.parseInteger(tokens[4], 0, 600);
    if (exerciseId === null || reps === null || minutes === null) {
      return ["ERR INVALID"];
    }
    return [mutations.logSession(store, tokens[1], exerciseId, reps, minutes)];
  }
  if (command === "LIST") {
    if (tokens.length === 1) {
      return query.listExercises(store);
    }
    if (tokens.length === 2 && parser.validCondition(tokens[1])) {
      return query.listExercises(store, tokens[1]);
    }
    return ["ERR INVALID"];
  }
  if (command === "RANK") {
    if (tokens.length !== 2 || !parser.validWord(tokens[1])) {
      return ["ERR INVALID"];
    }
    const result = ranking.rankPatient(store, tokens[1]);
    return result.error === null ? result.lines : [result.error];
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR INVALID"];
    }
    return [analytics.statsLine(store)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR INVALID"];
    }
    const action = history.undo(store);
    return [action === null ? "ERR NO_HISTORY" : "OK UNDO " + action];
  }
  return ["ERR INVALID"];
}

function execute(text) {
  const store = data.createStore();
  const output = [];
  for (const rawLine of text.split(/\r\n|\r|\n/)) {
    const tokens = parser.tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of route(store, tokens)) {
      output.push(line);
    }
  }
  return output;
}

function main() {
  const document = fs.readFileSync(0, "utf8");
  const lines = execute(document);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
module.exports = { execute, route };
