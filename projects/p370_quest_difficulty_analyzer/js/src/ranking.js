"use strict";

const parser = require("./parser");

const GRADES = ["TRIVIAL", "EASY", "NORMAL", "HARD", "BRUTAL"];
const THRESHOLDS = [20, 40, 60, 80];

function computeDifficulty(enemy, skills, timeLimit) {
  const risk = enemy * 3 + skills * 7;
  const slack = timeLimit - 100;
  let penalty = 0;
  if (slack < 0) {
    penalty = (-slack) * 2;
  }
  const raw = risk + penalty;
  return Math.floor((raw + 5) / 10);
}

function gradeOf(difficulty) {
  let index = 0;
  while (index < THRESHOLDS.length) {
    if (difficulty < THRESHOLDS[index]) {
      return GRADES[index];
    }
    index += 1;
  }
  return GRADES[GRADES.length - 1];
}

function gradeIndex(name) {
  let index = 0;
  for (const grade of GRADES) {
    if (grade === name) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function rank(entries, limit) {
  entries.sort((left, right) => {
    if (left.difficulty !== right.difficulty) {
      return right.difficulty - left.difficulty;
    }
    if (left.quest.qid < right.quest.qid) {
      return -1;
    }
    if (left.quest.qid > right.quest.qid) {
      return 1;
    }
    return 0;
  });
  if (entries.length > limit) {
    return entries.slice(0, limit);
  }
  return entries;
}

function cmdRate(store, args) {
  if (args.length !== 1) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const quest = store.findActive(args[0]);
  if (quest === null) {
    console.log("ERR NO_ENTRY");
    return;
  }
  const difficulty = computeDifficulty(quest.enemy, quest.skills, quest.timeLimit);
  console.log(`RATE ${quest.qid} ${difficulty} ${gradeOf(difficulty)}`);
}

module.exports = {
  GRADES,
  THRESHOLDS,
  computeDifficulty,
  gradeOf,
  gradeIndex,
  rank,
  cmdRate,
};
