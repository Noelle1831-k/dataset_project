"use strict";

// Deterministic multi-key ranking of the workforce.

const { argInt, idiv, inRange, need } = require("./parser");

function scoreOf(rec) {
  return idiv(rec.skill * rec.skill * 100, rec.salary + 1);
}

function rank(state, toks) {
  need(toks, 2);
  const k = inRange(argInt(toks, 1), 1, 1000);
  const rows = [];
  for (const empId of state.empIds()) {
    const rec = state.employees.get(empId);
    rows.push([scoreOf(rec), rec]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) {
      return right[0] - left[0];
    }
    if (left[1].skill !== right[1].skill) {
      return right[1].skill - left[1].skill;
    }
    if (left[1].salary !== right[1].salary) {
      return left[1].salary - right[1].salary;
    }
    return left[1].id - right[1].id;
  });
  const out = [];
  for (let index = 0; index < rows.length; index += 1) {
    if (index >= k) {
      break;
    }
    const rec = rows[index][1];
    out.push("TOP " + (index + 1) + " " + rec.id + " " + rec.name + " " + rows[index][0]);
  }
  out.push("END " + out.length);
  return out;
}

module.exports = { rank, scoreOf };
