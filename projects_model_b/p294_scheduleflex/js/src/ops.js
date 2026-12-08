"use strict";

const {
  LIMITS, makeTask, fitsWindow, intervalConflicts, validValues, validWindow,
} = require("./domain");
const { LexError, parseIdentifier, parseInteger, requireKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const TASK_FIELDS = new Set(["name", "prio", "dur", "deadline"]);

function createOperationEngine(repository = createRegistry(), journal = createJournal()) {
  const repo = repository;
  const history = journal;

  function commit(before, line) {
    history.push(before);
    return [line];
  }

  function register(args) {
    requireKeys(args, ["id", "name", "prio", "dur", "deadline"]);
    const id = parseIdentifier(args.id);
    const name = parseIdentifier(args.name);
    const prio = parseInteger(args.prio);
    const dur = parseInteger(args.dur);
    const deadline = parseInteger(args.deadline);
    if (!validValues(name, prio, dur, deadline)) {
      throw new LexError("RANGE");
    }
    if (repo.contains(id)) {
      throw new LexError("DUPLICATE");
    }
    const before = repo.snapshot();
    repo.add(makeTask(id, name, prio, dur, deadline));
    return commit(before, `OK REGISTER ${id}`);
  }

  function update(args) {
    requireKeys(args, ["id", "field", "value"]);
    const id = parseIdentifier(args.id);
    if (!TASK_FIELDS.has(args.field)) {
      throw new LexError("SYNTAX");
    }
    const current = repo.get(id);
    if (!current) {
      throw new LexError("NOT_FOUND");
    }
    const value = args.field === "name"
      ? parseIdentifier(args.value)
      : parseInteger(args.value);
    const candidate = current.clone();
    candidate[args.field] = value;
    if (!validValues(candidate.name, candidate.prio, candidate.dur, candidate.deadline)) {
      throw new LexError("RANGE");
    }
    if (candidate.scheduled) {
      const blocked = !fitsWindow(candidate.start, candidate.dur,
        repo.windowBegin, repo.windowEnd)
        || candidate.end > candidate.deadline
        || intervalConflicts(candidate.start, candidate.dur,
          repo.reservations(id));
      if (blocked) {
        throw new LexError("CONFLICT");
      }
    }
    const before = repo.snapshot();
    repo.replace(candidate);
    return commit(before, `OK UPDATE ${id} ${args.field}=${value}`);
  }

  function remove(args) {
    requireKeys(args, ["id"]);
    const id = parseIdentifier(args.id);
    if (!repo.contains(id)) {
      throw new LexError("NOT_FOUND");
    }
    const before = repo.snapshot();
    repo.remove(id);
    return commit(before, `OK REMOVE ${id}`);
  }

  function setWindow(args) {
    requireKeys(args, ["begin", "end"]);
    const begin = parseInteger(args.begin);
    const end = parseInteger(args.end);
    if (!validWindow(begin, end)) {
      throw new LexError("RANGE");
    }
    for (const task of repo.allTasks()) {
      if (task.scheduled && !fitsWindow(task.start, task.dur, begin, end)) {
        throw new LexError("CONFLICT");
      }
    }
    const before = repo.snapshot();
    repo.setWindow(begin, end);
    return commit(before, `OK WINDOW ${begin} ${end}`);
  }

  function schedule(args) {
    requireKeys(args, ["id", "start"]);
    const id = parseIdentifier(args.id);
    const task = repo.get(id);
    if (!task) {
      throw new LexError("NOT_FOUND");
    }
    if (task.scheduled) {
      throw new LexError("STATE");
    }
    const start = parseInteger(args.start);
    if (start < 0 || start > LIMITS.horizonEnd) {
      throw new LexError("RANGE");
    }
    if (!fitsWindow(start, task.dur, repo.windowBegin, repo.windowEnd)) {
      throw new LexError("CONFLICT");
    }
    if (start + task.dur > task.deadline) {
      throw new LexError("CONFLICT");
    }
    if (intervalConflicts(start, task.dur, repo.reservations())) {
      throw new LexError("CONFLICT");
    }
    const before = repo.snapshot();
    task.start = start;
    return commit(before, `OK SCHEDULE ${id} ${start} ${task.end}`);
  }

  function rollback(args) {
    requireKeys(args, [], ["steps"]);
    const steps = parseInteger(args.steps === undefined ? "1" : args.steps);
    if (steps < 1 || steps > 1000) {
      throw new LexError("RANGE");
    }
    const result = history.rollback(steps);
    if (result.applied === 0 || !result.restored) {
      throw new LexError("EMPTY");
    }
    repo.restore(result.restored);
    return [`OK ROLLBACK ${result.applied}`];
  }

  return { repository: repo, journal: history, register, update, remove, setWindow, schedule, rollback };
}

module.exports = { createOperationEngine };
