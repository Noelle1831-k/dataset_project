"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Roster, questScore, questGrade } = require("./store");
const { UndoStack } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function runCommand(tokens, roster, undo) {
  const command = tokens[0];
  if (command === "ADD") {
    if (tokens.length !== 5) {
      return [parser.ERR_ARGS];
    }
    if (!parser.validId(tokens[1])) {
      return [parser.ERR_ID];
    }
    const params = parser.parseParams(tokens.slice(2, 5));
    if (params === null) {
      return [parser.ERR_NUM];
    }
    if (!parser.inParamRange(params[0], params[1], params[2])) {
      return [parser.ERR_RANGE];
    }
    const result = mutations.addQuest(roster, undo, tokens[1], params[0], params[1], params[2]);
    if (result.code !== "OK") {
      return [result.code];
    }
    const score = questScore(result.quest);
    return ["OK ADD " + tokens[1] + " " + score + " " + questGrade(score)];
  }
  if (command === "UPDATE") {
    if (tokens.length !== 5) {
      return [parser.ERR_ARGS];
    }
    if (!parser.validId(tokens[1])) {
      return [parser.ERR_ID];
    }
    const params = parser.parseParams(tokens.slice(2, 5));
    if (params === null) {
      return [parser.ERR_NUM];
    }
    if (!parser.inParamRange(params[0], params[1], params[2])) {
      return [parser.ERR_RANGE];
    }
    const result = mutations.updateQuest(roster, undo, tokens[1], params[0], params[1], params[2]);
    if (result.code !== "OK") {
      return [result.code];
    }
    const score = questScore(result.quest);
    return ["OK UPDATE " + tokens[1] + " " + score + " " + questGrade(score)];
  }
  if (command === "DEL") {
    if (tokens.length !== 2) {
      return [parser.ERR_ARGS];
    }
    if (!parser.validId(tokens[1])) {
      return [parser.ERR_ID];
    }
    const result = mutations.deleteQuest(roster, undo, tokens[1]);
    if (result.code !== "OK") {
      return [result.code];
    }
    return ["OK DEL " + tokens[1]];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return [parser.ERR_ARGS];
    }
    const reverted = undo.revert(roster);
    if (reverted === null) {
      return ["EMPTY_HISTORY"];
    }
    return ["OK UNDO " + reverted.action + " " + reverted.qid];
  }
  if (command === "RATE") {
    if (tokens.length !== 2) {
      return [parser.ERR_ARGS];
    }
    if (!parser.validId(tokens[1])) {
      return [parser.ERR_ID];
    }
    return [query.rateQuest(roster, tokens[1])];
  }
  if (command === "TOP") {
    if (tokens.length !== 2 && tokens.length !== 3) {
      return [parser.ERR_ARGS];
    }
    const width = parser.positiveK(tokens[1]);
    if (width === null) {
      return [parser.ERR_K];
    }
    let grade = "ALL";
    if (tokens.length === 3) {
      if (!parser.validGrade(tokens[2])) {
        return [parser.ERR_GRADE];
      }
      grade = tokens[2];
    }
    return ranking.topLines(roster, width, grade);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return [parser.ERR_ARGS];
    }
    return [analytics.statsLine(roster)];
  }
  return [parser.ERR_UNKNOWN];
}

function main() {
  const roster = new Roster();
  const undo = new UndoStack();
  const text = fs.readFileSync(0, "utf8");
  const inputLines = text.split(/\r?\n/);
  const outputs = [];
  for (let i = 0; i < inputLines.length; i += 1) {
    const line = inputLines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      outputs.push(parser.ERR_ARGS);
      continue;
    }
    const produced = runCommand(tokens, roster, undo);
    for (let j = 0; j < produced.length; j += 1) {
      outputs.push(produced[j]);
    }
  }
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { runCommand, main };
