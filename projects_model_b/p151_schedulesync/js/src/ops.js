'use strict';
// Stateful command operations and schedule policy enforcement.
const { buildTask, updateTask } = require('./domain');
const { validToken, parseUint } = require('./lexer');
const { createRegistry } = require('./registry');
const { createJournal } = require('./journal');
const { runFilter } = require('./search');
const { runReport } = require('./metrics');

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function registerCommand(pairs) {
    const built = buildTask(pairs);
    if (built.error) {
      return ['ERR ' + built.error];
    }
    if (registry.resolveTask(built.task.id) !== null) {
      return ['ERR EXISTS'];
    }
    if (registry.findConflict(built.task) !== null) {
      return ['ERR CONFLICT'];
    }
    journal.capture(registry);
    registry.registerTask(built.task);
    return [`OK REGISTER id=${built.task.id} rev=${registry.revision} ` +
      `count=${registry.count()}`];
  }

  function updateCommand(pairs) {
    const id = pairs.id;
    if (typeof id !== 'string' || !validToken(id, 20)) {
      return ['ERR ARG'];
    }
    const changes = Object.create(null);
    for (const key of Object.keys(pairs)) {
      if (key !== 'id') {
        changes[key] = pairs[key];
      }
    }
    const current = registry.resolveTask(id);
    if (current === null) {
      return ['ERR NOT_FOUND'];
    }
    const changed = updateTask(current, changes);
    if (changed.error) {
      return ['ERR ' + changed.error];
    }
    if (registry.findConflict(changed.task, id) !== null) {
      return ['ERR CONFLICT'];
    }
    journal.capture(registry);
    registry.replaceTask(changed.task);
    return [`OK UPDATE id=${changed.task.id} rev=${registry.revision} ` +
      `count=${registry.count()}`];
  }

  function removeCommand(pairs) {
    const keys = Object.keys(pairs);
    if (keys.length !== 1 || keys[0] !== 'id') {
      return ['ERR ARG'];
    }
    const id = pairs.id;
    if (!validToken(id, 20)) {
      return ['ERR ARG'];
    }
    if (registry.resolveTask(id) === null) {
      return ['ERR NOT_FOUND'];
    }
    journal.capture(registry);
    registry.deleteTask(id);
    return [`OK REMOVE id=${id} rev=${registry.revision} ` +
      `count=${registry.count()}`];
  }

  function rollbackCommand(pairs) {
    for (const key of Object.keys(pairs)) {
      if (key !== 'steps') {
        return ['ERR ARG'];
      }
    }
    let steps = 1;
    if ('steps' in pairs) {
      steps = parseUint(pairs.steps);
      if (steps === null) {
        return ['ERR FORMAT'];
      }
      if (steps < 1 || steps > 100000) {
        return ['ERR RANGE'];
      }
    }
    if (!journal.rollback(registry, steps)) {
      return ['ERR EMPTY'];
    }
    return [`OK ROLLBACK steps=${steps} rev=${registry.revision} ` +
      `count=${registry.count()}`];
  }

  return {
    handle(command, pairs) {
      let lines;
      if (command === 'REGISTER') {
        lines = registerCommand(pairs);
      } else if (command === 'UPDATE') {
        lines = updateCommand(pairs);
      } else if (command === 'REMOVE') {
        lines = removeCommand(pairs);
      } else if (command === 'ROLLBACK') {
        lines = rollbackCommand(pairs);
      } else if (command === 'FILTER') {
        lines = runFilter(registry.allTasks(), pairs);
      } else if (command === 'REPORT') {
        lines = runReport(registry.allTasks(), pairs);
      } else {
        lines = ['ERR UNKNOWN_CMD'];
      }
      return { lines };
    },
  };
}

module.exports = { createEngine };
