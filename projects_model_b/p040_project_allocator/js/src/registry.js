/* Indexed entity repository and aggregate status counters. */
const {
  createState, taskStatus, STATUS_DONE, STATUS_BLOCKED, STATUS_LATE,
} = require("./domain");

function createRegistry() {
  let state = createState();

  function hasProject() {
    return state.project !== null;
  }

  function reset(project) {
    state = { project, roles: {}, tasks: {} };
  }

  function replace(nextState) {
    state = nextState;
  }

  function role(name) {
    return Object.prototype.hasOwnProperty.call(state.roles, name)
      ? state.roles[name] : null;
  }

  function task(tid) {
    return Object.prototype.hasOwnProperty.call(state.tasks, tid)
      ? state.tasks[tid] : null;
  }

  function addRole(entity) {
    state.roles[entity.name] = entity;
  }

  function addTask(entity) {
    state.tasks[entity.tid] = entity;
  }

  function counts() {
    const result = { total: 0, done: 0, blocked: 0, late: 0, active: 0 };
    const ids = Object.keys(state.tasks);
    result.total = ids.length;
    const elapsed = state.project.elapsed;
    const deadline = state.project.deadline;
    for (const tid of ids) {
      const status = taskStatus(state.tasks[tid], state.tasks, elapsed, deadline);
      if (status === STATUS_DONE) result.done += 1;
      else if (status === STATUS_BLOCKED) result.blocked += 1;
      else if (status === STATUS_LATE) result.late += 1;
      else result.active += 1;
    }
    return result;
  }

  return {
    getState: () => state, hasProject, reset, replace, role, task,
    addRole, addTask, counts,
  };
}

module.exports = { createRegistry };
