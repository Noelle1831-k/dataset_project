"use strict";

const { bandFor, efficiency } = require("./domain");
const { parseKeyValues, validId } = require("./lexer");

function createMetricsService(registry) {
  function statistics() {
    const employees = registry.all();
    if (employees.length === 0) {
      return "ERR EMPTY";
    }
    const values = employees.map((item) => efficiency(item)).sort((a, b) => a - b);
    let total = 0;
    for (const value of values) {
      total += value;
    }
    let highLoad = 0;
    let lowMorale = 0;
    for (const item of employees) {
      if (item.load >= 80) {
        highLoad += 1;
      }
      if (item.morale < 50) {
        lowMorale += 1;
      }
    }
    const count = values.length;
    return `STATS count=${count} avg_eff=${Math.floor(total / count)} ` +
      `median_eff=${values[Math.floor(count / 2)]} max_eff=${values[count - 1]} ` +
      `min_eff=${values[0]} high_load=${highLoad} low_morale=${lowMorale}`;
  }

  function detail(args) {
    if (args.length !== 1) {
      return "ERR SYNTAX";
    }
    const values = parseKeyValues(args, ["id"]);
    if (values === null || values.id === undefined) {
      return "ERR SYNTAX";
    }
    if (!validId(values.id)) {
      return "ERR ARG";
    }
    const employee = registry.get(values.id);
    if (employee === null) {
      return "ERR NOT_FOUND";
    }
    const eff = efficiency(employee);
    return `DETAIL id=${employee.ident} role=${employee.role} skill=${employee.skill} ` +
      `morale=${employee.morale} load=${employee.load} eff=${eff} band=${bandFor(eff)}`;
  }

  function report(args) {
    return args.length === 0 ? statistics() : detail(args);
  }

  return { report, statistics };
}

module.exports = { createMetricsService };
