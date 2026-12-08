// Rollup statistics and report-line rendering.
const search = require("./search");

function integerMean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(state, registry, capacity) {
  const employees = registry.all();
  return {
    meanSkill: integerMean(employees.map((employee) => employee.skill)),
    medianSalary: lowerMedian(employees.map((employee) => employee.salary)),
    capacity,
  };
}

function renderReport(state, registry, capacity, role, sortKey, top) {
  const metrics = evaluateMetrics(state, registry, capacity);
  const profit = state.totalRevenue - state.totalCost;
  const lines = [
    `REPORT turn=${state.turn} capital=${state.capital} revenue=${state.totalRevenue} cost=${state.totalCost} profit=${profit} staff=${registry.count()}`,
    `METRICS mean_skill=${metrics.meanSkill} median_salary=${metrics.medianSalary} capacity=${metrics.capacity}`,
  ];
  if (role !== undefined) {
    lines.push(
      `FILTER role=${role} count=${search.filterStaff(registry.all(), role).length}`
    );
  }
  const chosen = search.leaderboard(registry.all(), role, sortKey, top);
  if (chosen.length === 0) {
    lines.push("EMPTY");
    return lines;
  }
  chosen.forEach((employee, index) => {
    lines.push(
      `EMP rank=${index + 1} id=${employee.id} role=${employee.role} skill=${employee.skill} salary=${employee.salary}`
    );
  });
  return lines;
}

module.exports = { evaluateMetrics, integerMean, lowerMedian, renderReport };
