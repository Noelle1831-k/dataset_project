/* Stateful command policies and mutations for TimePlan. */
const lexer = require("./lexer");
const domain = require("./domain");
const search = require("./search");
const metrics = require("./metrics");

const ERR_ARG = "ERR ARG";
const ERR_CMD = "ERR CMD";
const ERR_DUP = "ERR DUP";
const ERR_NOT_FOUND = "ERR NOTFOUND";
const ERR_CONFLICT = "ERR CONFLICT";
const ERR_RANGE = "ERR RANGE";

function createOperationEngine(registry, journal) {
  function register(fields) {
    const wanted = ["id", "title", "priority", "est", "deadline"];
    if (lexer.unknownKeys(fields, wanted) || !lexer.requireKeys(fields, wanted)) return [ERR_ARG];
    const task = domain.buildTask(fields);
    if (task === null) return [ERR_ARG];
    if (registry.get(task.id) !== null) return [ERR_DUP];
    journal.capture(registry.snapshot());
    registry.add(task);
    return [`OK REGISTER id=${task.id} priority=${task.priority} est=${task.est} deadline=${task.deadline}`];
  }

  function update(fields) {
    const allowed = ["id", "title", "priority", "est", "deadline"];
    if (lexer.unknownKeys(fields, allowed) || !lexer.requireKeys(fields, ["id"])) return [ERR_ARG];
    const task = registry.get(fields.id);
    if (task === null) return [ERR_NOT_FOUND];
    const changed = allowed.slice(1).filter((key) => Object.prototype.hasOwnProperty.call(fields, key));
    if (changed.length !== 1) return [ERR_ARG];
    const field = changed[0];
    let parsed = null;
    if (field === "title") {
      parsed = lexer.validName(fields.title, lexer.MAX_TITLE_LEN) ? fields.title : null;
    } else if (field === "priority") {
      parsed = lexer.decodeInt(fields.priority, 1, 5);
    } else if (field === "est") {
      parsed = lexer.decodeInt(fields.est, 1, 1440);
    } else {
      parsed = lexer.decodeInt(fields.deadline, 0, domain.MAX_DAY);
      if (parsed !== null && task.length > 0 && task.start + task.length > (parsed + 1) * 1440) return [ERR_ARG];
    }
    if (parsed === null) return [ERR_ARG];
    journal.capture(registry.snapshot());
    task[field] = parsed;
    return [`OK UPDATE id=${task.id} field=${field} value=${parsed}`];
  }

  function plan(fields) {
    const wanted = ["id", "start", "len"];
    if (lexer.unknownKeys(fields, wanted) || !lexer.requireKeys(fields, wanted)) return [ERR_ARG];
    const task = registry.get(fields.id);
    if (task === null) return [ERR_NOT_FOUND];
    if (domain.taskStatus(task) === domain.STATUS_DONE) return [ERR_ARG];
    const start = lexer.decodeInt(fields.start, 0, domain.MAX_MINUTES);
    const length = lexer.decodeInt(fields.len, 1, 1440);
    if (start === null || length === null || length > domain.taskRemaining(task)) return [ERR_ARG];
    const end = start + length;
    if (end > domain.deadlineLimit(task) || end > domain.MAX_MINUTES) return [ERR_ARG];
    if (registry.findConflict(task.id, start, end) !== null) return [ERR_CONFLICT];
    journal.capture(registry.snapshot());
    task.start = start;
    task.length = length;
    return [`OK PLAN id=${task.id} start=${start} end=${end} remaining=${domain.taskRemaining(task)}`];
  }

  function log(fields) {
    const wanted = ["id", "minutes"];
    if (lexer.unknownKeys(fields, wanted) || !lexer.requireKeys(fields, wanted)) return [ERR_ARG];
    const task = registry.get(fields.id);
    if (task === null) return [ERR_NOT_FOUND];
    const minutes = lexer.decodeInt(fields.minutes, 1, 1440);
    if (minutes === null || domain.taskStatus(task) === domain.STATUS_DONE || minutes > domain.taskRemaining(task)) {
      return [ERR_ARG];
    }
    journal.capture(registry.snapshot());
    task.spent += minutes;
    return [`OK LOG id=${task.id} spent=${task.spent} remaining=${domain.taskRemaining(task)} status=${domain.taskStatus(task)}`];
  }

  function remove(fields) {
    if (lexer.unknownKeys(fields, ["id"]) || !lexer.requireKeys(fields, ["id"])) return [ERR_ARG];
    const task = registry.get(fields.id);
    if (task === null) return [ERR_NOT_FOUND];
    journal.capture(registry.snapshot());
    registry.remove(task.id);
    return [`OK REMOVE id=${task.id}`];
  }

  function filter(fields) {
    const query = search.decodeFilter(fields);
    if (query === null) return [ERR_ARG];
    const rows = search.select(registry.all(), query);
    const lines = [`COUNT ${rows.length}`];
    for (const task of rows) lines.push(metrics.renderTask(task));
    return lines;
  }

  function rollback(fields) {
    if (lexer.unknownKeys(fields, ["n"]) || !lexer.requireKeys(fields, ["n"])) return [ERR_ARG];
    const steps = lexer.decodeInt(fields.n, 1, 100000);
    if (steps === null) return [ERR_ARG];
    const restored = journal.rollback(steps, registry);
    if (restored === null) return [ERR_RANGE];
    return [`OK ROLLBACK n=${steps} tasks=${restored}`];
  }

  return { register, update, plan, log, remove, filter, rollback };
}

module.exports = { createOperationEngine };
