"use strict";

const MAX_HISTORY = 8192;

function makeStore() {
  return { emps: [], tasks: [], history: [] };
}

function findEmp(store, empId) {
  let index = 0;
  while (index < store.emps.length) {
    if (store.emps[index].id === empId) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function findTask(store, taskId) {
  for (let index = 0; index < store.tasks.length; index += 1) {
    if (store.tasks[index].id === taskId) {
      return index;
    }
  }
  return -1;
}

function empLoad(store, empId) {
  let total = 0;
  for (const task of store.tasks) {
    if (task.status === "active" && task.emp === empId) {
      total += task.effort;
    }
  }
  return total;
}

function activeTaskCount(store, empId) {
  let count = 0;
  for (const task of store.tasks) {
    if (task.status === "active" && task.emp === empId) {
      count += 1;
    }
  }
  return count;
}

function insertEmp(store, emp) {
  let position = 0;
  while (position < store.emps.length && store.emps[position].id < emp.id) {
    position += 1;
  }
  store.emps.splice(position, 0, emp);
}

function insertTask(store, task) {
  let position = 0;
  while (position < store.tasks.length && store.tasks[position].id < task.id) {
    position += 1;
  }
  store.tasks.splice(position, 0, task);
}

function removeEmp(store, empId) {
  const index = findEmp(store, empId);
  if (index < 0) {
    return null;
  }
  return store.emps.splice(index, 1)[0];
}

function removeTask(store, taskId) {
  const index = findTask(store, taskId);
  if (index < 0) {
    return null;
  }
  return store.tasks.splice(index, 1)[0];
}

function pushHistory(store, record) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(record);
}

function cloneTask(task) {
  return {
    id: task.id,
    project: task.project,
    skill: task.skill,
    effort: task.effort,
    priority: task.priority,
    status: task.status,
    emp: task.emp,
  };
}

module.exports = {
  MAX_HISTORY,
  makeStore,
  findEmp,
  findTask,
  empLoad,
  activeTaskCount,
  insertEmp,
  insertTask,
  removeEmp,
  removeTask,
  pushHistory,
  cloneTask,
};
