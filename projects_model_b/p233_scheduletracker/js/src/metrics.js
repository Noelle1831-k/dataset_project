// Integer-only statistical rollups and canonical report rendering.
const { DAY_MINUTES } = require("./domain");
const { bestTask } = require("./search");

function sortedDurations(tasks) {
  const durations = [];
  for (const task of tasks) {
    durations.push(task.duration);
  }
  durations.sort((left, right) => left - right);
  return durations;
}

function medianDuration(values) {
  const count = values.length;
  if (count === 0) return 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return values[middle];
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function percentileNearestRank(values, numerator, denominator) {
  const count = values.length;
  if (count === 0) return 0;
  const rank = Math.floor((numerator * count + denominator - 1) / denominator);
  return values[Math.max(0, rank - 1)];
}

function countConflicts(tasks) {
  let pairs = 0;
  for (let left = 0; left < tasks.length; left += 1) {
    for (let right = left + 1; right < tasks.length; right += 1) {
      if (tasks[left].overlaps(tasks[right])) pairs += 1;
    }
  }
  return pairs;
}

function computeMetrics(tasks) {
  const count = tasks.length;
  const values = sortedDurations(tasks);
  let minutes = 0;
  for (const duration of values) minutes += duration;
  const mean = count === 0 ? 0 : Math.floor(minutes / count);
  const median = medianDuration(values);
  const p90 = percentileNearestRank(values, 9, 10);
  const conflicts = countConflicts(tasks);
  const utilization = count === 0 ? 0 : Math.min(10000, Math.floor(minutes * 10000 / DAY_MINUTES));
  const top = bestTask(tasks);
  return { count, minutes, mean, median, p90, conflicts, utilization, top: top ? top.taskId : "-" };
}

function renderReport(registry) {
  const metrics = computeMetrics(registry.allTasks());
  return `REPORT tasks=${metrics.count} minutes=${metrics.minutes} mean=${metrics.mean} ` +
    `median=${metrics.median} p90=${metrics.p90} conflicts=${metrics.conflicts} ` +
    `utilization_bps=${metrics.utilization} top=${metrics.top}`;
}

module.exports = { computeMetrics, renderReport, medianDuration, percentileNearestRank, countConflicts };
