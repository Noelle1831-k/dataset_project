/* Ordered repository factory with snapshots and slot conflict lookup. */
const { cloneTask, taskStatus } = require("./domain");

function createRegistry() {
  const tasks = new Map();
  const order = [];

  function add(task) {
    if (tasks.has(task.id)) return false;
    tasks.set(task.id, task);
    order.push(task.id);
    return true;
  }

  function get(taskId) {
    return tasks.has(taskId) ? tasks.get(taskId) : null;
  }

  function remove(taskId) {
    if (!tasks.has(taskId)) return false;
    tasks.delete(taskId);
    const at = order.indexOf(taskId);
    if (at >= 0) order.splice(at, 1);
    return true;
  }

  function all() {
    return order.map((taskId) => tasks.get(taskId));
  }

  function snapshot() {
    return all().map(cloneTask);
  }

  function restore(rows) {
    tasks.clear();
    order.length = 0;
    for (const row of rows) add(cloneTask(row));
  }

  function countStatus(status) {
    let total = 0;
    for (const task of all()) if (taskStatus(task) === status) total += 1;
    return total;
  }

  function findConflict(taskId, start, end) {
    for (const task of all()) {
      if (task.id === taskId || task.length === 0) continue;
      if (taskStatus(task) === "planned" && start < task.start + task.length && task.start < end) {
        return task;
      }
    }
    return null;
  }

  return { add, get, remove, all, snapshot, restore, countStatus, findConflict };
}

module.exports = { createRegistry };
