"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function requireCount(tokens, expected) {
  if (tokens.length !== expected) {
    throw new parser.CommandError("ERR SYNTAX");
  }
}

function execute(tokens, store, journal) {
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  if (command === "INIT") {
    requireCount(tokens, 1);
    store.clear();
    journal.clear();
    return ["OK INIT"];
  }
  if (command === "ADD") {
    requireCount(tokens, 6);
    const skill = mutations.createSkill(store, journal, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5]);
    const score = analytics.difficulty(skill);
    return ["OK ADD " + skill.skillId + " " + score + " " + analytics.tierFor(score)];
  }
  if (command === "UPDATE") {
    requireCount(tokens, 5);
    const pair = mutations.updateSkill(store, journal, tokens[1], tokens[2], tokens[3], tokens[4]);
    const fresh = pair[1];
    const score = analytics.difficulty(fresh);
    return ["OK UPDATE " + fresh.skillId + " " + score + " " + analytics.tierFor(score)];
  }
  if (command === "DEL") {
    requireCount(tokens, 2);
    const removed = mutations.deleteSkill(store, journal, tokens[1]);
    return ["OK DEL " + removed.skillId];
  }
  if (command === "EVAL") {
    requireCount(tokens, 2);
    const skillId = parser.parsePositive(tokens[1]);
    const skill = store.get(skillId);
    if (skill === null) {
      throw new parser.CommandError("ERR NOT_FOUND");
    }
    const score = analytics.difficulty(skill);
    return ["EVAL " + skillId + " " + score + " " + analytics.tierFor(score)];
  }
  if (command === "STATE") {
    requireCount(tokens, 2);
    const skillId = parser.parsePositive(tokens[1]);
    const skill = store.get(skillId);
    if (skill === null) {
      throw new parser.CommandError("ERR NOT_FOUND");
    }
    const score = analytics.difficulty(skill);
    return ["STATE " + skillId + " " + skill.name + " " + skill.attr + " " + skill.complexity + " " + skill.progression + " " + score + " " + analytics.tierFor(score)];
  }
  if (command === "QUERY") {
    requireCount(tokens, 2);
    const wanted = parser.parseTier(tokens[1]);
    const found = query.queryTier(store, wanted);
    const lines = ["QUERY " + found.length];
    for (const skill of found) {
      const score = analytics.difficulty(skill);
      lines.push("ITEM " + skill.skillId + " " + skill.name + " " + score + " " + analytics.tierFor(score));
    }
    return lines;
  }
  if (command === "RANK") {
    requireCount(tokens, 2);
    const limit = parser.parsePositive(tokens[1]);
    const rows = ranking.positionRows(store, limit);
    const lines = ["RANK " + rows.length];
    for (const row of rows) {
      lines.push("RANK " + row[0] + " " + row[1].skillId + " " + row[1].name + " " + row[2] + " " + row[3]);
    }
    return lines;
  }
  if (command === "STATS") {
    requireCount(tokens, 1);
    const values = analytics.statistics(store);
    return ["STATS " + values.join(" ")];
  }
  if (command === "UNDO") {
    requireCount(tokens, 1);
    const result = journal.undo(store);
    if (result === null) {
      throw new parser.CommandError("ERR EMPTY");
    }
    return ["OK UNDO " + result[0] + " " + result[1]];
  }
  if (command === "QUIT") {
    requireCount(tokens, 1);
    return null;
  }
  throw new parser.CommandError("ERR CMD");
}

function run() {
  const store = new Store();
  const journal = new historyModule.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const trimmed = raw.trim();
    if (trimmed.length === 0) {
      continue;
    }
    const tokens = parser.splitLine(trimmed);
    let result;
    try {
      result = execute(tokens, store, journal);
    } catch (error) {
      if (error instanceof parser.CommandError) {
        console.log(error.code);
      } else {
        console.log("ERR ARG");
      }
      continue;
    }
    if (result === null) {
      break;
    }
    for (const line of result) {
      console.log(line);
    }
  }
}

run();
