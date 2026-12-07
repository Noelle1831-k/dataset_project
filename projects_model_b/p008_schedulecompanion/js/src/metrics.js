"use strict";

const domain = require("./domain");
const search = require("./search");

function evaluateMetrics() {
  function aggregate(tasks) {
    const count = tasks.length;
    const durations = tasks.map((task) => task.dur).sort((left, right) => left - right);
    let total = 0;
    for (const value of durations) {
      total += value;
    }
    if (count === 0) {
      return {
        count: 0,
        total: 0,
        mean: 0,
        median: 0,
        p90: 0,
        overdue: 0,
        bands: domain.bandCounts([]),
      };
    }
    const mean = Math.floor(total / count);
    const mid = Math.floor(count / 2);
    let median;
    if (count % 2 === 1) {
      median = durations[mid];
    } else {
      median = Math.floor((durations[mid - 1] + durations[mid]) / 2);
    }
    let index = Math.floor((9 * count + 9) / 10) - 1;
    index = Math.min(Math.max(index, 0), count - 1);
    let overdue = 0;
    for (const task of tasks) {
      if (task.due === 0) {
        overdue += 1;
      }
    }
    return {
      count,
      total,
      mean,
      median,
      p90: durations[index],
      overdue,
      bands: domain.bandCounts(tasks),
    };
  }

  function reportLines(tasks) {
    const stats = aggregate(tasks);
    const bands = stats.bands;
    const header = "REPORT count=" + stats.count + " total=" + stats.total
      + " mean=" + stats.mean + " median=" + stats.median + " p90=" + stats.p90
      + " overdue=" + stats.overdue + " bands=" + bands.NOW + "/" + bands.SOON
      + "/" + bands.NEAR + "/" + bands.LATER;
    const lines = [header];
    for (const task of search.topK(tasks, 3)) {
      lines.push("TOP " + task.tid + " score=" + domain.taskScore(task));
    }
    lines.push("END count=" + stats.count);
    return lines;
  }

  return { aggregate, reportLines };
}

function renderError(code, detail) {
  if (detail) {
    return "ERR " + code + " " + detail;
  }
  return "ERR " + code;
}

module.exports = { evaluateMetrics, renderError };
