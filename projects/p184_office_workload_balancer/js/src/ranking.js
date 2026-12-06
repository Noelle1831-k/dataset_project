"use strict";

const parser = require("./parser");
const store = require("./store");

function employeeViews(state) {
  const views = [];
  for (const emp of state.emps) {
    const load = store.empLoad(state, emp.id);
    views.push({
      id: emp.id,
      name: emp.name,
      load,
      remaining: emp.capacity - load,
    });
  }
  return views;
}

function rankEmployees(state) {
  const views = employeeViews(state);
  views.sort((left, right) => {
    if (left.load !== right.load) {
      return right.load - left.load;
    }
    if (left.remaining !== right.remaining) {
      return left.remaining - right.remaining;
    }
    return left.id - right.id;
  });
  return views;
}

function cmdTop(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseInteger(args[0], 1, 100000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const ranked = rankEmployees(state);
  const rows = ["TOP " + String(limit)];
  let count = 0;
  for (const view of ranked) {
    if (count >= limit) {
      break;
    }
    count += 1;
    rows.push(
      String(count) +
        " " +
        String(view.id) +
        " " +
        view.name +
        " " +
        String(view.load) +
        " " +
        String(view.remaining)
    );
  }
  rows.push("END " + String(count));
  return rows;
}

module.exports = { employeeViews, rankEmployees, cmdTop };
