"use strict";

const { CommandError } = require("./lexer");
const { cloneTask } = require("./domain");

function createOperationEngine(repository, journal) {
  function checkpoint() {
    journal.remember(repository);
  }

  return {
    register(task) {
      if (repository.get(task.taskId) !== undefined) throw new CommandError("DUPLICATE");
      checkpoint();
      repository.add(task);
    },
    update(taskId, field, value) {
      const task = repository.get(taskId);
      if (task === undefined) throw new CommandError("NOT_FOUND");
      const replacement = cloneTask(task);
      if (field === "title") {
        replacement.title = value;
      } else if (field === "priority") {
        replacement.priority = value;
      } else if (field === "duration") {
        replacement.duration = value;
        if (replacement.start >= 0 && repository.hasConflict(replacement)) {
          throw new CommandError("CONFLICT");
        }
      } else if (field === "status") {
        replacement.status = value;
      } else {
        throw new CommandError("FIELD");
      }
      checkpoint();
      repository.put(replacement);
    },
    schedule(taskId, start) {
      const task = repository.get(taskId);
      if (task === undefined) throw new CommandError("NOT_FOUND");
      if (task.status === "DONE" || task.start >= 0) throw new CommandError("STATE");
      const candidate = cloneTask(task);
      candidate.start = start;
      if (candidate.start + candidate.duration > 1440) throw new CommandError("RANGE");
      if (repository.hasConflict(candidate)) throw new CommandError("CONFLICT");
      checkpoint();
      repository.put(candidate);
    },
    remove(taskId) {
      if (repository.get(taskId) === undefined) throw new CommandError("NOT_FOUND");
      checkpoint();
      repository.remove(taskId);
    },
    rollback(count) {
      if (count < 1 || count > 100) throw new CommandError("RANGE");
      if (count > journal.available()) throw new CommandError("NO_HISTORY");
      journal.rollback(repository, count);
    },
  };
}

module.exports = { createOperationEngine };
