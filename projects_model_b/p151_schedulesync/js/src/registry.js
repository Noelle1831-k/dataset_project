'use strict';
// Indexed task repository with revision tracking and conflict lookup.
const { PLANNED, STATUSES, overlaps, cloneTask } = require('./domain');

function compareById(first, second) {
  if (first.id < second.id) {
    return -1;
  }
  if (first.id > second.id) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const tasks = new Map();
  let revision = 0;
  return {
    get revision() {
      return revision;
    },
    resolveTask(id) {
      return tasks.get(id) || null;
    },
    count() {
      return tasks.size;
    },
    allTasks() {
      return Array.from(tasks.values()).map(cloneTask).sort(compareById);
    },
    registerTask(task) {
      tasks.set(task.id, cloneTask(task));
      revision += 1;
    },
    replaceTask(task) {
      tasks.set(task.id, cloneTask(task));
      revision += 1;
    },
    deleteTask(id) {
      tasks.delete(id);
      revision += 1;
    },
    snapshot() {
      return {
        tasks: Array.from(tasks.values()).map(cloneTask),
        revision,
      };
    },
    restore(state) {
      tasks.clear();
      for (const task of state.tasks) {
        tasks.set(task.id, cloneTask(task));
      }
      revision = state.revision;
    },
    findConflict(candidate, excludeId) {
      const ordered = Array.from(tasks.values()).sort((first, second) => {
        if (first.start !== second.start) {
          return first.start - second.start;
        }
        return compareById(first, second);
      });
      for (const task of ordered) {
        if (task.id === excludeId || task.id === candidate.id) {
          continue;
        }
        if (overlaps(candidate, task)) {
          return task;
        }
      }
      return null;
    },
    statusCounts() {
      const counts = {};
      for (const status of STATUSES) {
        counts[status] = 0;
      }
      for (const task of tasks.values()) {
        counts[task.status] += 1;
      }
      return counts;
    },
    plannedCount() {
      let total = 0;
      for (const task of tasks.values()) {
        if (task.status === PLANNED) {
          total += 1;
        }
      }
      return total;
    },
  };
}

module.exports = { createRegistry };
