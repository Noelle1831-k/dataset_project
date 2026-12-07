"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const entities = require("./store");

function handleScore(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const rid = parser.parseId(tokens[1]);
  if (rid === null) {
    return "ERR BAD_ARG";
  }
  const rec = state.findRecord(rid);
  if (rec === null) {
    return "ERR NO_RECORD";
  }
  const score = analytics.scoreOf(rec.goals, rec.assists, rec.minutes, rec.shots);
  return "SCORE " + rid + " " + analytics.tierOf(score) + " " + analytics.bonusOf(rec.goals, rec.shots) + " " + analytics.penaltyOf(rec.minutes);
}

function handleTop(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG_COUNT";
  }
  const minTotal = parser.parseInteger(tokens[1]);
  if (minTotal === null) {
    return "ERR BAD_ARG";
  }
  if (minTotal < 0 || minTotal > 10000000) {
    return "ERR RANGE";
  }
  const limit = parser.parseInteger(tokens[2]);
  if (limit === null) {
    return "ERR BAD_ARG";
  }
  if (limit < 1 || limit > 1000) {
    return "ERR RANGE";
  }
  return ranking.formatTop(ranking.topRows(state, minTotal, limit));
}

function handleStats(state, tokens) {
  if (tokens.length !== 1) {
    return "ERR ARG_COUNT";
  }
  const records = query.recordsOfSport(state);
  const agg = analytics.statsOf(records);
  const athletes = state.athletesOfSport(state.sport).length;
  return analytics.formatStats(athletes, agg);
}

function handle(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return "";
  }
  const verb = parser.commandOf(tokens);
  if (verb === "QUIT") {
    return null;
  }
  if (verb === "INIT") {
    return mutations.initSession(state, tokens);
  }
  if (!state.initialized) {
    return "ERR NO_INIT";
  }
  if (verb === "ADD") {
    return mutations.addAthlete(state, tokens);
  }
  if (verb === "RECORD") {
    return mutations.addRecord(state, tokens);
  }
  if (verb === "EDIT") {
    return mutations.editRecord(state, tokens);
  }
  if (verb === "DEL") {
    return mutations.deleteRecord(state, tokens);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR ARG_COUNT";
    }
    return history.undo(state);
  }
  if (verb === "SCORE") {
    return handleScore(state, tokens);
  }
  if (verb === "TOP") {
    return handleTop(state, tokens);
  }
  if (verb === "STATS") {
    return handleStats(state, tokens);
  }
  return "ERR UNKNOWN";
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const state = new entities.Store();
  const lines = input.split("\n");
  const output = [];
  for (let idx = 0; idx < lines.length; idx += 1) {
    const text = lines[idx].trim();
    if (text.length === 0) {
      continue;
    }
    const result = handle(state, text);
    if (result === null) {
      break;
    }
    output.push(result);
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
