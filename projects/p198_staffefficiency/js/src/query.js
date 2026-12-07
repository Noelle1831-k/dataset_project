const store = require("./store");

function employeeLine(emp) {
  let status = emp.task;
  if (status === "") {
    status = "-";
  }
  return `E ${emp.id} ${emp.role} ${emp.skill} ${emp.perf} ${emp.wage} ` +
    `${emp.trainings} ${emp.completed} ${status} ${emp.priority} ${emp.effort}`;
}

function listRecords(state) {
  const records = [];
  for (const emp of store.sortedEmployees(state)) {
    records.push(employeeLine(emp));
  }
  return records;
}

function queryRole(state, role) {
  const matches = [];
  for (const emp of store.sortedEmployees(state)) {
    if (emp.role === role) {
      matches.push(emp);
    }
  }
  return matches;
}

function queryMinPerf(state, minimum) {
  const matches = [];
  for (const emp of store.sortedEmployees(state)) {
    if (emp.perf >= minimum) {
      matches.push(emp);
    }
  }
  return matches;
}

function findId(state, empId) {
  for (const emp of state.employees) {
    if (emp.id === empId) {
      return emp;
    }
  }
  return null;
}

function isIdle(emp) {
  if (emp.task === "-" || emp.task === "") {
    return true;
  }
  return false;
}

module.exports = {
  employeeLine,
  listRecords,
  queryRole,
  queryMinPerf,
  findId,
  isIdle,
};
