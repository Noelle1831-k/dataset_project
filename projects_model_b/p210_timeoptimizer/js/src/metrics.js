"use strict";

function durationStats(tasks) {
  const n = tasks.length;
  if (n === 0) return { total: 0, avg: 0, median: 0, p90: 0 };
  const values = tasks.map((task) => task.dur).sort((left, right) => left - right);
  const total = values.reduce((acc, value) => acc + value, 0);
  const avg = Math.floor(total / n);
  let median;
  if (n % 2 === 1) {
    median = values[Math.floor(n / 2)];
  } else {
    const lower = values[n / 2 - 1];
    const upper = values[n / 2];
    median = Math.floor((lower + upper) / 2);
  }
  const rank = Math.floor((9 * n + 9) / 10);
  const p90 = values[rank - 1];
  return { total, avg, median, p90 };
}

function formatPlan(plan) {
  const body = plan.order.length > 0 ? plan.order.join(",") : "-";
  return `PLAN count=${plan.count} makespan=${plan.makespan} late=${plan.late} total_late=${plan.totalLate} order=${body}`;
}

function formatFilter(ids) {
  const body = ids.length > 0 ? ids.join(",") : "-";
  return `FILTER count=${ids.length} ids=${body}`;
}

function evaluateMetrics(tasks, plan, version) {
  const stats = durationStats(tasks);
  const done = tasks.filter((task) => task.done).length;
  const pending = tasks.length - done;
  return { ...stats, done, pending, late: plan.late, totalLate: plan.totalLate, version };
}

function reportLine(tasks, plan, version) {
  const m = evaluateMetrics(tasks, plan, version);
  return `REPORT tasks=${tasks.length} done=${m.done} pending=${m.pending} total=${m.total} ` +
    `avg=${m.avg} median=${m.median} p90=${m.p90} late=${m.late} ` +
    `total_late=${m.totalLate} version=${m.version}`;
}

module.exports = { durationStats, formatPlan, formatFilter, evaluateMetrics, reportLine };
