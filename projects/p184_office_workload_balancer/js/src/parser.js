"use strict";

const MAX_TOKEN = 31;
const MAX_ID = 1000000;
const MAX_MINUTES = 100000;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token, low, high) {
  if (token === undefined || token.length === 0) {
    return null;
  }
  if (!/^[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validToken(token) {
  if (token === undefined) {
    return false;
  }
  if (token.length < 1 || token.length > MAX_TOKEN) {
    return false;
  }
  return /^[\x00-\x7F]+$/.test(token);
}

function validateEmployeeArgs(args) {
  if (args.length !== 4) {
    return { record: null, error: "SYNTAX" };
  }
  const empId = parseInteger(args[0], 1, MAX_ID);
  const capacity = parseInteger(args[3], 1, MAX_MINUTES);
  if (empId === null || capacity === null) {
    return { record: null, error: "ARG" };
  }
  if (!validToken(args[1]) || !validToken(args[2])) {
    return { record: null, error: "ARG" };
  }
  return {
    record: { id: empId, name: args[1], skill: args[2], capacity },
    error: null,
  };
}

function validateTaskArgs(args) {
  if (args.length !== 5) {
    return { record: null, error: "SYNTAX" };
  }
  const taskId = parseInteger(args[0], 1, MAX_ID);
  const effort = parseInteger(args[3], 1, MAX_MINUTES);
  const priority = parseInteger(args[4], 1, 5);
  if (taskId === null || effort === null || priority === null) {
    return { record: null, error: "ARG" };
  }
  if (!validToken(args[1]) || !validToken(args[2])) {
    return { record: null, error: "ARG" };
  }
  return {
    record: {
      id: taskId,
      project: args[1],
      skill: args[2],
      effort,
      priority,
      status: "pending",
      emp: 0,
    },
    error: null,
  };
}

function parseTaskId(args) {
  if (args.length !== 1) {
    return { taskId: null, error: "SYNTAX" };
  }
  const taskId = parseInteger(args[0], 1, MAX_ID);
  if (taskId === null) {
    return { taskId: null, error: "ARG" };
  }
  return { taskId, error: null };
}

module.exports = {
  MAX_TOKEN,
  MAX_ID,
  MAX_MINUTES,
  splitLine,
  parseInteger,
  validToken,
  validateEmployeeArgs,
  validateTaskArgs,
  parseTaskId,
};
