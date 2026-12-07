"use strict";

const { APPROVED, employeeCapacity } = require("./domain");
const { parseInteger, requireKeys } = require("./lexer");

function basisPoints(used, capacity) {
  if (capacity <= 0) return 0;
  return Math.floor((used * 10000) / capacity);
}

function summaryReport(registry) {
  const counts = registry.countsByStatus();
  let approvedDays = 0;
  for (const item of registry.requests.values()) {
    if (item.status === APPROVED) approvedDays += item.days;
  }
  let usedTotal = 0;
  let capacity = 0;
  const departments = {};
  for (const employee of registry.employees.values()) {
    usedTotal += employee.used;
    capacity += employeeCapacity(employee);
    if (!Object.prototype.hasOwnProperty.call(departments, employee.dept)) {
      departments[employee.dept] = { people: 0, used: 0, capacity: 0 };
    }
    const dept = departments[employee.dept];
    dept.people += 1;
    dept.used += employee.used;
    dept.capacity += employeeCapacity(employee);
  }
  const lines = [`OK REPORT employees=${registry.employees.size} ` +
    `requests=${registry.requests.size} pending=${counts.PENDING} ` +
    `approved=${counts.APPROVED} rejected=${counts.REJECTED} ` +
    `cancelled=${counts.CANCELLED} approved_days=${approvedDays} ` +
    `used_total=${usedTotal} utilization_bp=${basisPoints(usedTotal, capacity)}`];
  for (const name of Object.keys(departments).sort()) {
    const dept = departments[name];
    lines.push(`DEPT dept=${name} employees=${dept.people} used=${dept.used} ` +
      `capacity=${dept.capacity} utilization_bp=${basisPoints(dept.used, dept.capacity)}`);
  }
  return lines;
}

function leaderboardReport(registry, top) {
  const ranked = Array.from(registry.employees.values());
  ranked.sort((left, right) => (right.used - left.used) || (left.emp < right.emp ? -1 : left.emp > right.emp ? 1 : 0));
  const shown = ranked.slice(0, top);
  const lines = [`OK REPORT mode=leaderboard count=${shown.length} top=${top}`];
  shown.forEach((employee, index) => {
    lines.push(`RANK rank=${index + 1} emp=${employee.emp} dept=${employee.dept} ` +
      `used=${employee.used} balance=${employee.balance} ` +
      `capacity=${employeeCapacity(employee)} ` +
      `utilization_bp=${basisPoints(employee.used, employeeCapacity(employee))}`);
  });
  return lines;
}

function renderReport(registry, args) {
  requireKeys(args, [], ["mode", "top"]);
  const mode = (args.mode !== undefined ? args.mode : "summary").toLowerCase();
  if (mode === "summary") {
    if (args.top !== undefined) {
      const error = new Error("ARG");
      error.code = "ARG";
      throw error;
    }
    return summaryReport(registry);
  }
  if (mode === "leaderboard") {
    const top = parseInteger(args.top !== undefined ? args.top : "3", 1, 20);
    return leaderboardReport(registry, top);
  }
  const error = new Error("ARG");
  error.code = "ARG";
  throw error;
}

module.exports = { basisPoints, summaryReport, leaderboardReport, renderReport };
