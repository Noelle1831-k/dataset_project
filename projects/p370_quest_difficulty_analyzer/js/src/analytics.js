"use strict";

const ranking = require("./ranking");

function summarize(store) {
  const quests = store.active();
  const difficulties = [];
  const histogram = {};
  for (const grade of ranking.GRADES) {
    histogram[grade] = 0;
  }
  for (const quest of quests) {
    const difficulty = ranking.computeDifficulty(quest.enemy, quest.skills, quest.timeLimit);
    difficulties.push(difficulty);
    histogram[ranking.gradeOf(difficulty)] += 1;
  }
  difficulties.sort((left, right) => left - right);
  const count = difficulties.length;
  let total = 0;
  for (const value of difficulties) {
    total += value;
  }
  let mean = 0;
  let median = 0;
  let high = 0;
  let low = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    median = difficulties[Math.floor((count - 1) / 2)];
    high = difficulties[count - 1];
    low = difficulties[0];
  }
  return { count, total, mean, median, high, low, histogram };
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const report = summarize(store);
  console.log(`STATS ${report.count} ${report.total} ${report.mean} ${report.median} ${report.high} ${report.low}`);
  for (const grade of ranking.GRADES) {
    console.log(`HIST ${grade} ${report.histogram[grade]}`);
  }
}

module.exports = { summarize, cmdStats };
