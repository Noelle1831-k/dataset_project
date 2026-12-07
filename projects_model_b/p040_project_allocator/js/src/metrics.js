/* Integer statistical rollups, scoring and report rendering. */
const { taskStatus, STATUS_DONE } = require("./domain");

function meanInt(values) {
  if (values.length === 0) return 0;
  const total = values.reduce((sum, value) => sum + value, 0);
  return Math.floor(total / values.length);
}

function medianInt(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileInt(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function outlierCount(values) {
  if (values.length === 0) return 0;
  const threshold = meanInt(values) * 2;
  let count = 0;
  for (const value of values) if (value > threshold) count += 1;
  return count;
}

function scoreComponents(state, counts) {
  const project = state.project;
  const completion = counts.total ? Math.floor(counts.done * 10000 / counts.total) : 0;
  const roleNames = Object.keys(state.roles);
  const skillTotal = roleNames.reduce((sum, name) => sum + state.roles[name].skill, 0);
  const capacity = skillTotal * project.elapsed;
  const used = roleNames.reduce((sum, name) => sum + state.roles[name].worked, 0);
  const utilization = capacity ? Math.floor(used * 10000 / capacity) : 0;
  const budgetBp = Math.floor(Math.max(0, project.budget - project.spent) * 10000 /
    project.budget);
  const overrun = Math.max(0, project.elapsed - project.deadline);
  const deadlineBp = Math.max(0, 10000 - overrun * 1000);
  const finalScore = Math.floor((4500 * completion + 2500 * utilization +
    2000 * budgetBp + 1000 * deadlineBp) / 10000);
  let rating = "D";
  if (finalScore >= 9000) rating = "S";
  else if (finalScore >= 8000) rating = "A";
  else if (finalScore >= 7000) rating = "B";
  else if (finalScore >= 6000) rating = "C";
  return { completion, utilization, budgetBp, deadlineBp, finalScore, rating };
}

function buildReport(state) {
  const project = state.project;
  const ids = Object.keys(state.tasks);
  let done = 0;
  let late = 0;
  let blocked = 0;
  for (const tid of ids) {
    const task = state.tasks[tid];
    const status = taskStatus(task, state.tasks, project.elapsed, project.deadline);
    if (status === STATUS_DONE) done += 1;
    if (!task.done && project.elapsed >= project.deadline) late += 1;
    if (!task.done && task.dep && !state.tasks[task.dep].done) blocked += 1;
  }
  const counts = { total: ids.length, done };
  const scored = scoreComponents(state, counts);
  const capacity = Object.keys(state.roles)
    .reduce((sum, name) => sum + state.roles[name].skill, 0) * project.elapsed;
  const used = Object.keys(state.roles)
    .reduce((sum, name) => sum + state.roles[name].worked, 0);
  const efforts = ids.map((tid) => state.tasks[tid].effort);
  const remainings = ids.map((tid) => state.tasks[tid].remaining);
  const priorities = ids.map((tid) => state.tasks[tid].priority);
  const lines = [
    `OK REPORT tasks=${counts.total} done=${done} late=${late} blocked=${blocked}`,
    `WORK capacity=${capacity} used=${used} utilization_bp=${scored.utilization}`,
    `FIN budget=${project.budget} spent=${project.spent} budget_bp=${scored.budgetBp} ` +
      `deadline=${project.deadline} elapsed=${project.elapsed} ` +
      `deadline_bp=${scored.deadlineBp}`,
    `SCORE completion_bp=${scored.completion} final=${scored.finalScore} ` +
      `rating=${scored.rating}`,
    `STATS mean_effort=${meanInt(efforts)} median_remaining=${medianInt(remainings)} ` +
      `p90_priority=${percentileInt(priorities, 90)} ` +
      `outliers=${outlierCount(efforts)}`,
  ];
  const roleNames = Object.keys(state.roles).sort();
  for (const name of roleNames) {
    const role = state.roles[name];
    lines.push(`ROLE name=${role.name} skill=${role.skill} rate=${role.rate} ` +
      `worked=${role.worked}`);
  }
  lines.push("END");
  return lines;
}

module.exports = { meanInt, medianInt, percentileInt, outlierCount,
  scoreComponents, buildReport };
