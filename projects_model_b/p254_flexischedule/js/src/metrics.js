"use strict";

const { DAY_MINUTES, slotEnd, taskSlack } = require("./domain");

function renderTask(task) {
  const slot = task.slot_start < 0 ? "NONE" : `${task.slot_start}-${slotEnd(task)}`;
  return `TASK id=${task.id} title=${task.title} priority=${task.priority} ` +
    `duration=${task.duration} category=${task.category} status=${task.status} ` +
    `slot=${slot} slack=${taskSlack(task)}`;
}

function renderRank(position, task, metric, value) {
  return `RANK pos=${position} id=${task.id} title=${task.title} metric=${metric} value=${value}`;
}

function percentile(values, numerator, denominator) {
  const rank = Math.max(1, Math.floor((numerator * values.length + denominator - 1) / denominator));
  return values[Math.min(values.length - 1, rank - 1)];
}

function evaluateMetrics(tasks) {
  const total = tasks.length;
  const active = tasks.filter((task) => task.status === "ACTIVE");
  const done = total - active.length;
  const occupied = active.reduce((sum, task) => sum + task.duration, 0);
  const utilBp = Math.floor(occupied * 10000 / DAY_MINUTES);
  const prioritySum = tasks.reduce((sum, task) => sum + task.priority, 0);
  const avg = total ? Math.floor(prioritySum * 2000 / total) : 0;
  const durations = tasks.map((task) => task.duration).sort((a, b) => a - b);
  const median = total ? durations[Math.floor((total - 1) / 2)] : 0;
  const p90 = total ? percentile(durations, 9, 10) : 0;
  const starts = active.filter((task) => task.slot_start >= 0).map((task) => task.slot_start);
  const earliest = starts.length ? Math.min(...starts) : "NONE";
  const latest = starts.length ? Math.max(...starts) : "NONE";
  return `REPORT total=${total} active=${active.length} done=${done} util_bp=${utilBp} ` +
    `avg_priority_bp=${avg} median_duration=${median} p90_duration=${p90} ` +
    `earliest=${earliest} latest=${latest}`;
}

module.exports = { renderTask, renderRank, percentile, evaluateMetrics };
