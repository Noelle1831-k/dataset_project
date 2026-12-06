"use strict";

const store = require("./store");

function employeeMetrics(st, emp) {
  const load = store.empLoad(st, emp.id);
  const active = store.empActiveCount(st, emp.id);
  const util = store.utilBp(load, emp.cap);
  return { load: load, active: active, util: util };
}

function rankRows(st, limit) {
  const rows = [];
  for (const emp of st.emps.values()) {
    const metrics = employeeMetrics(st, emp);
    rows.push({
      util: metrics.util,
      load: metrics.load,
      active: metrics.active,
      id: emp.id,
      name: emp.name,
      cap: emp.cap
    });
  }
  rows.sort(function (left, right) {
    if (left.util !== right.util) {
      return right.util - left.util;
    }
    if (left.load !== right.load) {
      return right.load - left.load;
    }
    return left.id - right.id;
  });
  return rows.slice(0, limit);
}

function rankEmps(st, k) {
  const rows = rankRows(st, k);
  const lines = ["RANK " + k + " of " + store.empCount(st)];
  let place = 0;
  for (const row of rows) {
    place += 1;
    lines.push("R " + place + " E" + row.id + " " + row.name +
      " util=" + row.util + " load=" + row.load + "/" + row.cap +
      " active=" + row.active);
  }
  return lines;
}

module.exports = { employeeMetrics, rankRows, rankEmps };
