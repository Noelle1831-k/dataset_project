"use strict";

const store = require("./store");

function recordEmpAdd(state, emp) {
  const copy = {
    id: emp.id,
    name: emp.name,
    skill: emp.skill,
    capacity: emp.capacity,
  };
  store.pushHistory(state, { kind: "del_emp", emp: copy });
}

function recordTaskAdd(state, task) {
  store.pushHistory(state, { kind: "del_task", task: store.cloneTask(task) });
}

function recordTaskChange(state, task) {
  store.pushHistory(state, {
    kind: "restore_task",
    task: store.cloneTask(task),
  });
}

function recordTaskDelete(state, task) {
  store.pushHistory(state, {
    kind: "restore_task",
    task: store.cloneTask(task),
  });
}

function undoLast(state) {
  if (state.history.length === 0) {
    return ["ERR EMPTY"];
  }
  const record = state.history.pop();
  if (record.kind === "del_emp") {
    if (store.findEmp(state, record.emp.id) >= 0) {
      store.removeEmp(state, record.emp.id);
    }
  } else if (record.kind === "del_task") {
    if (store.findTask(state, record.task.id) >= 0) {
      store.removeTask(state, record.task.id);
    }
  } else if (record.kind === "restore_task") {
    const task = record.task;
    const index = store.findTask(state, task.id);
    if (index >= 0) {
      state.tasks[index] = store.cloneTask(task);
    } else {
      store.insertTask(state, store.cloneTask(task));
    }
  }
  return ["OK UNDO"];
}

module.exports = {
  recordEmpAdd,
  recordTaskAdd,
  recordTaskChange,
  recordTaskDelete,
  undoLast,
};
