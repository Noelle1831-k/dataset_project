// Indexed entity registry implemented as a module-scoped factory.
function createRegistry() {
  const tasks = new Map();

  function count() {
    return tasks.size;
  }

  function get(taskId) {
    return tasks.get(taskId);
  }

  function contains(taskId) {
    return tasks.has(taskId);
  }

  function add(task) {
    if (tasks.has(task.taskId)) {
      return false;
    }
    tasks.set(task.taskId, task);
    return true;
  }

  function replace(task) {
    tasks.set(task.taskId, task);
    return true;
  }

  function remove(taskId) {
    const removed = tasks.get(taskId);
    tasks.delete(taskId);
    return removed;
  }

  function allTasks() {
    const keys = Array.from(tasks.keys()).sort((left, right) => left - right);
    return keys.map((key) => tasks.get(key));
  }

  function totalMinutes() {
    let total = 0;
    for (const task of tasks.values()) {
      total += task.duration;
    }
    return total;
  }

  function snapshot() {
    const state = new Map();
    for (const [taskId, task] of tasks.entries()) {
      state.set(taskId, task.clone());
    }
    return state;
  }

  function restore(state) {
    tasks.clear();
    for (const [taskId, task] of state.entries()) {
      tasks.set(Number(taskId), task.clone());
    }
  }

  return { count, get, contains, add, replace, remove, allTasks, totalMinutes, snapshot, restore };
}

module.exports = { createRegistry };
