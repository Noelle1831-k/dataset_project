"use strict";

function sortedProgress(registry) {
  const values = registry.allTasks().map((task) => task.progress);
  values.sort((left, right) => left - right);
  return values;
}

function integerMean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function integerMedian(values) {
  if (values.length === 0) return 0;
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 0) {
    return Math.floor((values[middle - 1] + values[middle]) / 2);
  }
  return values[middle];
}

function percentileNearest(values, percent) {
  if (values.length === 0) return 0;
  let rank = Math.floor((percent * values.length + 99) / 100) - 1;
  if (rank < 0) rank = 0;
  return values[rank];
}

function outliersCount(values) {
  if (values.length === 0) return 0;
  const q1 = values[Math.floor((values.length - 1) / 4)];
  const q3 = values[Math.floor((3 * (values.length - 1)) / 4)];
  const spread = q3 - q1;
  const low = q1 - spread;
  const high = q3 + spread;
  let count = 0;
  for (const value of values) {
    if (value < low || value > high) count += 1;
  }
  return count;
}

function teamHeader(registry, shown) {
  const counts = registry.countStatus();
  const values = sortedProgress(registry);
  return "LEADERBOARD " +
    `count=${shown} tasks=${values.length} pending=${counts.PENDING} ` +
    `active=${counts.ACTIVE} done=${counts.DONE} mean=${integerMean(values)} ` +
    `median=${integerMedian(values)} p90=${percentileNearest(values, 90)} ` +
    `outliers=${outliersCount(values)}`;
}

function ownerRows(registry) {
  const rows = [];
  for (const owner of registry.ownerNames()) {
    let assigned = 0;
    let done = 0;
    let progressTotal = 0;
    let load = 0;
    for (const taskId of registry.ownerIds(owner)) {
      const task = registry.get(taskId);
      if (!task) continue;
      assigned += 1;
      progressTotal += task.progress;
      if (task.progress === 100) done += 1;
      load += Math.floor(task.priority * task.effort * (100 - task.progress) / 100);
    }
    if (assigned === 0) continue;
    const score = Math.floor(progressTotal * 100 / assigned);
    rows.push({ owner, score, done, active: assigned - done, load });
  }
  rows.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.done !== right.done) return right.done - left.done;
    if (left.load !== right.load) return left.load - right.load;
    if (left.owner < right.owner) return -1;
    if (left.owner > right.owner) return 1;
    return 0;
  });
  return rows;
}

function leaderboard(registry, top) {
  const rows = ownerRows(registry);
  const selected = rows.slice(0, top);
  const lines = [teamHeader(registry, selected.length)];
  for (let index = 0; index < selected.length; index += 1) {
    const row = selected[index];
    lines.push(`RANK rank=${index + 1} owner=${row.owner} score=${row.score} ` +
      `done=${row.done} active=${row.active} load=${row.load}`);
  }
  return lines;
}

module.exports = {
  sortedProgress, integerMean, integerMedian, percentileNearest, outliersCount,
  teamHeader, ownerRows, leaderboard,
};
