/* Predicate scanning, multi-key sorting and canonical task rendering. */
const { taskStatus } = require("./domain");

function taskMatches(state, task, status, roleName, tid, minPriority,
                     effortMin, effortMax) {
  if (status !== "all" && taskStatus(task, state.tasks, state.project.elapsed,
      state.project.deadline) !== status) return false;
  if (roleName && task.role !== roleName) return false;
  if (tid && task.tid !== tid) return false;
  if (task.priority < minPriority) return false;
  return task.effort >= effortMin && task.effort <= effortMax;
}

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortTasks(tasks, sortKey, state) {
  const ordered = tasks.slice();
  ordered.sort((left, right) => {
    if (sortKey === "id") return compareText(left.tid, right.tid);
    if (sortKey === "remaining") {
      return (right.remaining - left.remaining) ||
        compareText(left.tid, right.tid);
    }
    if (sortKey === "status") {
      const elapsed = state.project.elapsed;
      const deadline = state.project.deadline;
      const leftStatus = taskStatus(left, state.tasks, elapsed, deadline);
      const rightStatus = taskStatus(right, state.tasks, elapsed, deadline);
      return compareText(leftStatus, rightStatus) ||
        (right.priority - left.priority) || compareText(left.tid, right.tid);
    }
    return (right.priority - left.priority) || compareText(left.tid, right.tid);
  });
  return ordered;
}

function filterTasks(state, status, roleName, tid, minPriority,
                     effortMin, effortMax, sortKey) {
  const matches = [];
  for (const task of Object.values(state.tasks)) {
    if (taskMatches(state, task, status, roleName, tid, minPriority,
        effortMin, effortMax)) matches.push(task);
  }
  return sortTasks(matches, sortKey, state);
}

function renderTask(state, task) {
  const dep = task.dep || "-";
  const doneAt = task.doneAt >= 0 ? String(task.doneAt) : "-";
  const status = taskStatus(task, state.tasks, state.project.elapsed,
    state.project.deadline);
  return `TASK id=${task.tid} role=${task.role} status=${status} ` +
    `rem=${task.remaining} effort=${task.effort} priority=${task.priority} ` +
    `dep=${dep} done_at=${doneAt}`;
}

module.exports = { taskMatches, sortTasks, filterTasks, renderTask };
