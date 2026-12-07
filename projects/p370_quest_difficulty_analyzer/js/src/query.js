"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

const MAX_DIFFICULTY = 10000;
const DEFAULT_LIMIT = 10000;

function parseFilters(args) {
  if (args.length === 0) {
    return { grade: "ANY", low: 0, high: MAX_DIFFICULTY, limit: DEFAULT_LIMIT };
  }
  if (args.length !== 4) {
    return { error: "ERR BAD_ARGS" };
  }
  const grade = args[0];
  if (grade !== "ANY" && ranking.gradeIndex(grade) < 0) {
    return { error: "ERR BAD_GRADE" };
  }
  const low = parser.parseUint(args[1]);
  const high = parser.parseUint(args[2]);
  const limit = parser.parseUint(args[3]);
  if (low === null || high === null || limit === null) {
    return { error: "ERR BAD_ARGS" };
  }
  if (!parser.inRange(low, 0, MAX_DIFFICULTY)) {
    return { error: "ERR RANGE" };
  }
  if (!parser.inRange(high, 0, MAX_DIFFICULTY)) {
    return { error: "ERR RANGE" };
  }
  if (low > high) {
    return { error: "ERR RANGE" };
  }
  if (!parser.inRange(limit, 1, parser.MAX_LIMIT)) {
    return { error: "ERR RANGE" };
  }
  return { grade, low, high, limit };
}

function collect(store, grade, low, high) {
  const entries = [];
  for (const quest of store.active()) {
    const difficulty = ranking.computeDifficulty(quest.enemy, quest.skills, quest.timeLimit);
    if (difficulty < low || difficulty > high) {
      continue;
    }
    if (grade !== "ANY" && ranking.gradeOf(difficulty) !== grade) {
      continue;
    }
    entries.push({ difficulty, quest });
  }
  return entries;
}

function cmdQuery(store, args) {
  const filters = parseFilters(args);
  if (filters.error !== undefined) {
    console.log(filters.error);
    return;
  }
  const entries = collect(store, filters.grade, filters.low, filters.high);
  const ranked = ranking.rank(entries, filters.limit);
  console.log(`QUERY ${ranked.length}`);
  for (const entry of ranked) {
    const grade = ranking.gradeOf(entry.difficulty);
    console.log(`${entry.quest.qid} ${entry.difficulty} ${grade}`);
  }
}

module.exports = { parseFilters, collect, cmdQuery };
