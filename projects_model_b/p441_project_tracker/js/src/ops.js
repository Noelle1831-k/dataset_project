"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function normalizeStatus(project, progressGiven, newProgress, newStatus) {
  if (newStatus === null) {
    if (progressGiven && newProgress < domain.MAX_PROGRESS &&
        project.status === domain.STATUS_DONE) {
      project.status = domain.STATUS_OPEN;
    }
  }
  if (progressGiven) {
    project.progress = newProgress;
  }
  if (newStatus !== null) {
    project.status = newStatus;
    if (newStatus === domain.STATUS_DONE) {
      project.progress = domain.MAX_PROGRESS;
    }
  }
  if (project.progress === domain.MAX_PROGRESS) {
    project.status = domain.STATUS_DONE;
  } else if (project.status === domain.STATUS_DONE) {
    project.progress = domain.MAX_PROGRESS;
  }
}

function applyRegister(registry, journal, args) {
  let error = lexer.requireKeys(args, ["id", "owner", "title", "budget", "due"]);
  if (error) {
    return { error, lines: [] };
  }
  const pid = lexer.parseWord(args.id, 32);
  if (pid === null) {
    return { error: "BAD_ID", lines: [] };
  }
  const owner = lexer.parseWord(args.owner, 32);
  if (owner === null) {
    return { error: "BAD_OWNER", lines: [] };
  }
  const title = lexer.parseWord(args.title, 32);
  if (title === null) {
    return { error: "BAD_TITLE", lines: [] };
  }
  const budget = lexer.parseInteger(args.budget, 0, domain.MAX_BUDGET);
  if (budget === null) {
    return { error: "BAD_BUDGET", lines: [] };
  }
  const due = lexer.parseInteger(args.due, 0, domain.MAX_DUE);
  if (due === null) {
    return { error: "BAD_DUE", lines: [] };
  }
  if (registry.contains(pid)) {
    return { error: "DUPLICATE", lines: [] };
  }
  journal.record("REGISTER", pid, registry.cloneState());
  registry.add(domain.buildProject(pid, title, owner, budget, due));
  return { error: null, lines: ["OK REGISTER id=" + pid + " count=" + registry.size()] };
}

function applyUpdate(registry, journal, args) {
  const error = lexer.requireKeys(args, ["id"], ["progress", "status", "tasks"]);
  if (error) {
    return { error, lines: [] };
  }
  const pid = lexer.parseWord(args.id, 32);
  if (pid === null) {
    return { error: "BAD_ID", lines: [] };
  }
  const project = registry.get(pid);
  if (project === undefined) {
    return { error: "NOT_FOUND", lines: [] };
  }
  const progressGiven = Object.prototype.hasOwnProperty.call(args, "progress");
  const statusGiven = Object.prototype.hasOwnProperty.call(args, "status");
  const tasksGiven = Object.prototype.hasOwnProperty.call(args, "tasks");
  if (!progressGiven && !statusGiven && !tasksGiven) {
    return { error: "ARG_MISSING", lines: [] };
  }
  let newProgress = 0;
  if (progressGiven) {
    newProgress = lexer.parseInteger(args.progress, 0, domain.MAX_PROGRESS);
    if (newProgress === null) {
      return { error: "BAD_PROGRESS", lines: [] };
    }
  }
  let newStatus = null;
  if (statusGiven) {
    newStatus = domain.validStatus(args.status);
    if (newStatus === null) {
      return { error: "BAD_STATUS", lines: [] };
    }
  }
  let newTasks = 0;
  if (tasksGiven) {
    newTasks = lexer.parseInteger(args.tasks, 0, domain.MAX_TASKS);
    if (newTasks === null) {
      return { error: "BAD_TASKS", lines: [] };
    }
  }
  journal.record("UPDATE", pid, registry.cloneState());
  normalizeStatus(project, progressGiven, newProgress, newStatus);
  if (tasksGiven) {
    project.tasks = newTasks;
  }
  return { error: null, lines: ["OK UPDATE id=" + project.pid + " status=" +
    project.status + " progress=" + project.progress + " tasks=" + project.tasks] };
}

function applyRemove(registry, journal, args) {
  const error = lexer.requireKeys(args, ["id"]);
  if (error) {
    return { error, lines: [] };
  }
  const pid = lexer.parseWord(args.id, 32);
  if (pid === null) {
    return { error: "BAD_ID", lines: [] };
  }
  if (!registry.contains(pid)) {
    return { error: "NOT_FOUND", lines: [] };
  }
  journal.record("REMOVE", pid, registry.cloneState());
  registry.remove(pid);
  return { error: null, lines: ["OK REMOVE id=" + pid + " count=" + registry.size()] };
}

module.exports = { normalizeStatus, applyRegister, applyUpdate, applyRemove };
