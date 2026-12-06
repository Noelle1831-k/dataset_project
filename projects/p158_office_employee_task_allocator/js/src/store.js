"use strict";

const MAX_EMPS = 128;
const MAX_TASKS = 512;

function createStore() {
  return { emps: new Map(), tasks: new Map() };
}

function empCount(st) {
  return st.emps.size;
}

function taskCount(st) {
  return st.tasks.size;
}

function findEmp(st, eid) {
  if (st.emps.has(eid)) {
    return st.emps.get(eid);
  }
  return null;
}

function findTask(st, tid) {
  if (st.tasks.has(tid)) {
    return st.tasks.get(tid);
  }
  return null;
}

function insertEmp(st, emp) {
  st.emps.set(emp.id, emp);
}

function insertTask(st, task) {
  st.tasks.set(task.id, task);
}

function deleteEmp(st, eid) {
  if (st.emps.has(eid)) {
    st.emps.delete(eid);
    return true;
  }
  return false;
}

function deleteTask(st, tid) {
  if (st.tasks.has(tid)) {
    st.tasks.delete(tid);
    return true;
  }
  return false;
}

function taskState(task) {
  if (task.pct >= 100) {
    return "DONE";
  }
  return "OPEN";
}

function isActive(task) {
  return task.pct < 100;
}

function empLoad(st, eid) {
  let total = 0;
  for (const task of st.tasks.values()) {
    if (task.emp === eid && isActive(task)) {
      total += task.hours;
    }
  }
  return total;
}

function empActiveCount(st, eid) {
  let count = 0;
  for (const task of st.tasks.values()) {
    if (task.emp === eid && task.pct < 100) {
      count += 1;
    }
  }
  return count;
}

function empTasks(st, eid) {
  const picked = [];
  for (const task of st.tasks.values()) {
    if (task.emp === eid) {
      picked.push(task);
    }
  }
  return picked;
}

function empHasSkill(emp, skill) {
  for (const item of emp.skills) {
    if (item === skill) {
      return true;
    }
  }
  return false;
}

function utilBp(load, capacity) {
  if (capacity <= 0 || load <= 0) {
    return 0;
  }
  return Math.floor((load * 10000) / capacity);
}

function sortedEmps(st) {
  const rows = Array.from(st.emps.values());
  rows.sort(function (left, right) {
    return left.id - right.id;
  });
  return rows;
}

function sortedTasks(st) {
  const rows = Array.from(st.tasks.values());
  rows.sort(function (left, right) {
    return left.id - right.id;
  });
  return rows;
}

module.exports = {
  MAX_EMPS,
  MAX_TASKS,
  createStore,
  empCount,
  taskCount,
  findEmp,
  findTask,
  insertEmp,
  insertTask,
  deleteEmp,
  deleteTask,
  taskState,
  isActive,
  empLoad,
  empActiveCount,
  empTasks,
  empHasSkill,
  utilBp,
  sortedEmps,
  sortedTasks
};
