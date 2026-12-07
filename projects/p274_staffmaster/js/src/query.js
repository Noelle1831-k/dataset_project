"use strict";

const { parseInteger, parseRole } = require("./parser");

function matches(employee, role, minSkill, minMorale) {
  if (role !== "ALL" && employee.role !== role) {
    return false;
  }
  if (employee.skill < minSkill) {
    return false;
  }
  if (employee.morale < minMorale) {
    return false;
  }
  return true;
}

function compareEid(left, right) {
  if (left.eid < right.eid) {
    return -1;
  }
  if (left.eid > right.eid) {
    return 1;
  }
  return 0;
}

function filterEmployees(state, roleToken, minSkillToken, minMoraleToken) {
  const role = roleToken.toUpperCase() === "ALL" ? "ALL" : parseRole(roleToken);
  const minSkill = parseInteger(minSkillToken, 0, 100);
  const minMorale = parseInteger(minMoraleToken, 0, 100);
  const found = [];
  for (const employee of state.employees) {
    if (matches(employee, role, minSkill, minMorale)) {
      found.push(employee);
    }
  }
  found.sort(compareEid);
  return found;
}

module.exports = { matches, compareEid, filterEmployees };
