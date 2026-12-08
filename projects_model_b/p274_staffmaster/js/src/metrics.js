"use strict";
// Integer statistics and canonical report rendering.
const domain = require("./domain");

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.min(ordered.length - 1, Math.floor((ordered.length * percent) / 100));
  return ordered[index];
}

function summaryLines(state) {
  const employees = state.registry.all();
  const count = employees.length;
  const payroll = state.registry.payroll();
  const skills = [];
  const sats = [];
  let risky = 0;
  let star = 0;
  employees.forEach((employee) => {
    skills.push(employee.skill);
    sats.push(employee.satisfaction);
    if (domain.statusOf(employee) === "AT_RISK") risky += 1;
    if (domain.statusOf(employee) === "STAR") star += 1;
  });
  let avgSkill = 0;
  let avgSat = 0;
  let med = 0;
  let p90 = 0;
  if (count > 0) {
    let skillTotal = 0;
    let satTotal = 0;
    skills.forEach((value) => { skillTotal += value; });
    sats.forEach((value) => { satTotal += value; });
    avgSkill = Math.floor(skillTotal / count);
    avgSat = Math.floor(satTotal / count);
    med = median(skills);
    p90 = percentile(skills, 90);
  }
  return [`REPORT summary count=${count} budget=${state.budget} capacity=${state.capacity} payroll=${payroll} ` +
    `avg_skill=${avgSkill} avg_sat=${avgSat} median_skill=${med} p90_skill=${p90} risky=${risky} star=${star}`];
}

function employeeLines(employee) {
  return [domain.formatEmployee(employee)];
}

function filterLines(rows) {
  const lines = [`REPORT filter count=${rows.length}`];
  rows.forEach((employee) => lines.push(domain.formatEmployee(employee)));
  return lines;
}

function leaderLines(rows, params) {
  const metric = params.metric != null ? params.metric : "skill";
  const top = params.top != null ? params.top : 5;
  const lines = [`REPORT leader metric=${metric} top=${top}`];
  rows.forEach((employee, index) => {
    let value;
    if (metric === "skill") value = employee.skill;
    else if (metric === "perf") value = domain.performance(employee);
    else value = employee.satisfaction;
    lines.push(`RANK n=${index + 1} id=${employee.eid} value=${value}`);
  });
  return lines;
}

module.exports = { median, percentile, summaryLines, employeeLines, filterLines, leaderLines };
