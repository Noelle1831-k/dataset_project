"use strict";
// Integer statistical rollups and canonical output formatting.
const { score } = require("./domain");

function taskLine(task) {
  return `TASK id=${task.taskId} pri=${task.pri} start=${task.start} dur=${task.dur} done=${task.done} score=${score(task)}`;
}

function earliestId(tasks) {
  if (tasks.length === 0) return "-";
  return tasks.reduce((best, task) => {
    if (task.start < best.start) return task;
    if (task.start === best.start && task.taskId < best.taskId) return task;
    return best;
  }).taskId;
}

function latestId(tasks) {
  if (tasks.length === 0) return "-";
  return tasks.reduce((best, task) => {
    if (task.start > best.start) return task;
    if (task.start === best.start && task.taskId < best.taskId) return task;
    return best;
  }).taskId;
}

function evaluateReport(registry) {
  const tasks = Object.values(registry.tasks);
  const counts = registry.counters();
  let duration = 0;
  for (const task of tasks) duration += task.dur;
  const scores = tasks.map((task) => score(task)).sort((a, b) => a - b);
  let average = 0;
  let median = 0;
  let p90 = 0;
  if (counts.total > 0) {
    average = Math.floor(scores.reduce((sum, value) => sum + value, 0) / counts.total);
    median = scores[Math.floor((counts.total - 1) / 2)];
    p90 = scores[Math.floor(((counts.total - 1) * 9) / 10)];
  }
  return `REPORT count=${counts.total} pending=${counts.pending} done=${counts.done} dur_total=${duration} avg_score=${average} median_score=${median} p90_score=${p90} earliest=${earliestId(tasks)} latest=${latestId(tasks)}`;
}

module.exports = { taskLine, evaluateReport };
