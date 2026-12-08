"use strict";

const { CliError, parseIntStrict } = require("./lexer");

const CATEGORIES = ["WORK", "PERSONAL", "HEALTH", "STUDY"];
const STATUSES = ["PENDING", "PLANNED"];
const TITLE_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;

function parseTitle(text) {
  if (!TITLE_PATTERN.test(text)) {
    throw new CliError("BAD_ARG");
  }
  return text;
}

function parseCategory(text) {
  if (!CATEGORIES.includes(text)) {
    throw new CliError("BAD_ARG");
  }
  return text;
}

function parseStatus(text) {
  if (!STATUSES.includes(text)) {
    throw new CliError("BAD_ARG");
  }
  return text;
}

function createTask(idValue, title, category, priority, duration, deadline) {
  return {
    id: idValue,
    title,
    category,
    priority,
    duration,
    deadline,
    status: "PENDING",
    start: -1,
  };
}

function buildTask(fields) {
  const idValue = parseIntStrict(fields.id || "", 1, 999999);
  const title = parseTitle(fields.title || "");
  const category = parseCategory(fields.cat || "");
  const priority = parseIntStrict(fields.priority || "", 0, 100);
  const duration = parseIntStrict(fields.duration || "", 1, 480);
  const deadline = parseIntStrict(fields.deadline || "", 0, 1440);
  return createTask(idValue, title, category, priority, duration, deadline);
}

function cloneTask(task) {
  const copy = createTask(task.id, task.title, task.category, task.priority,
    task.duration, task.deadline);
  copy.status = task.status;
  copy.start = task.start;
  return copy;
}

function decodeUpdate(key, value) {
  if (key === "title") {
    return parseTitle(value);
  }
  if (key === "cat") {
    return parseCategory(value);
  }
  if (key === "status") {
    return parseStatus(value);
  }
  if (key === "priority") {
    return parseIntStrict(value, 0, 100);
  }
  if (key === "duration") {
    return parseIntStrict(value, 1, 480);
  }
  if (key === "deadline") {
    return parseIntStrict(value, 0, 1440);
  }
  throw new CliError("BAD_ARG");
}

function assignField(task, key, value) {
  if (key === "title") {
    task.title = value;
  } else if (key === "cat") {
    task.category = value;
  } else if (key === "status") {
    task.status = value;
    if (value === "PENDING") {
      task.start = -1;
    }
  } else if (key === "priority") {
    task.priority = value;
  } else if (key === "duration") {
    task.duration = value;
  } else if (key === "deadline") {
    task.deadline = value;
  } else {
    throw new CliError("BAD_ARG");
  }
}

module.exports = {
  CATEGORIES, STATUSES, parseTitle, parseCategory, parseStatus,
  createTask, buildTask, cloneTask, decodeUpdate, assignField,
};
