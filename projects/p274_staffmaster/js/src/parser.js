"use strict";

const ROLES = ["DEV", "OPS", "SALES", "HR"];
const TASKS = ["IDLE", "DEV", "OPS", "SALES", "SUPPORT", "HR"];
const TASK_BONUS = { IDLE: 0, DEV: 5, OPS: 3, SALES: 4, SUPPORT: 2, HR: 1 };

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(token, low, high) {
  if (token === undefined || token === null || token === "") {
    throw new CommandError("ARG");
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    throw new CommandError("ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    throw new CommandError("ARG");
  }
  if (low !== undefined && value < low) {
    throw new CommandError("RANGE");
  }
  if (high !== undefined && value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

function validToken(token) {
  if (token === undefined || token === null || token.length < 1 || token.length > 24) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const code = token.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) {
      return false;
    }
  }
  return true;
}

function normUpper(token) {
  return token === undefined || token === null ? "" : token.toUpperCase();
}

function parseRole(token) {
  const role = normUpper(token);
  if (!ROLES.includes(role)) {
    throw new CommandError("ROLE");
  }
  return role;
}

function parseTask(token) {
  const task = normUpper(token);
  if (!TASKS.includes(task)) {
    throw new CommandError("TASK");
  }
  return task;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function taskBonus(task) {
  return TASK_BONUS[task] === undefined ? 0 : TASK_BONUS[task];
}

module.exports = {
  ROLES, TASKS, TASK_BONUS, CommandError, splitLine, parseInteger,
  validToken, normUpper, parseRole, parseTask, clamp, taskBonus,
};
