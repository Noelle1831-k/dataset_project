"use strict";

const { endOf, scoreOf, statusName, STATUS_DONE } = require("./domain");

function compute(tasks) {
  const count = tasks.length;
  let done = 0;
  let totalDuration = 0;
  let totalScore = 0;
  const scores = [];
  for (const task of tasks) {
    if (task.status === STATUS_DONE) done += 1;
    totalDuration += task.duration;
    const value = scoreOf(task);
    totalScore += value;
    scores.push(value);
  }
  if (count === 0) {
    return {
      count: 0, open: 0, done: 0, totalDuration: 0, meanScore: 0,
      medianScore: 0, p90Score: 0, completionBp: 0,
    };
  }
  scores.sort((left, right) => left - right);
  let median = scores[Math.floor(count / 2)];
  if (count % 2 === 0) {
    median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
  }
  const rank = Math.floor((count * 90 + 99) / 100) - 1;
  const p90 = scores[Math.max(0, Math.min(rank, count - 1))];
  return {
    count,
    open: count - done,
    done,
    totalDuration,
    meanScore: Math.floor(totalScore / count),
    medianScore: median,
    p90Score: p90,
    completionBp: Math.floor(done * 10000 / count),
  };
}

function renderReport(stats) {
  return "REPORT count=" + stats.count + " open=" + stats.open +
    " done=" + stats.done + " total_duration=" + stats.totalDuration +
    " mean_score=" + stats.meanScore + " median_score=" + stats.medianScore +
    " p90_score=" + stats.p90Score + " completion_bp=" + stats.completionBp;
}

function taskRow(task) {
  return "ROW " + task.id + " " + task.title + " " + task.priority + " " +
    task.duration + " " + task.start + " " + endOf(task) + " " +
    statusName(task.status) + " " + task.progress + " " + scoreOf(task);
}

function renderRows(tasks) {
  const lines = ["FILTER total=" + tasks.length];
  for (const task of tasks) lines.push(taskRow(task));
  return lines;
}

function renderLeaderboard(tasks) {
  const lines = ["LEADERBOARD n=" + tasks.length];
  for (let index = 0; index < tasks.length; index += 1) {
    lines.push("RANK " + (index + 1) + " " + tasks[index].id + " " +
      scoreOf(tasks[index]));
  }
  return lines;
}

module.exports = { compute, renderReport, taskRow, renderRows, renderLeaderboard };
