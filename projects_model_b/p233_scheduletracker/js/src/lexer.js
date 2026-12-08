// Protocol token decoding, bounds, and strict scalar validation.
const INT_PATTERN = /^-?[0-9]+$/;
const NAME_PATTERN = /^[A-Za-z0-9_-]{1,32}$/;

const limits = {
  idMin: 1,
  idMax: 999999,
  dayMinutes: 1440,
  startMin: 0,
  startMax: 1439,
  durationMin: 1,
  durationMax: 600,
  priorityMin: 1,
  priorityMax: 5,
  rollbackMax: 100000,
  limitMax: 100000,
};

function splitLine(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text) {
  if (typeof text !== "string" || !INT_PATTERN.test(text)) {
    return undefined;
  }
  return Number.parseInt(text, 10);
}

function validId(value) {
  return value !== undefined && value >= limits.idMin && value <= limits.idMax;
}

function validName(text) {
  return typeof text === "string" && NAME_PATTERN.test(text);
}

function validStart(value) {
  return value !== undefined && value >= limits.startMin && value <= limits.startMax;
}

function validDuration(value) {
  return value !== undefined && value >= limits.durationMin && value <= limits.durationMax;
}

function validPriority(value) {
  return value !== undefined && value >= limits.priorityMin && value <= limits.priorityMax;
}

function validWindow(start, end) {
  return validStart(start) && Number.isInteger(end) && end > start && end <= limits.dayMinutes;
}

function validSteps(value) {
  return value !== undefined && value >= 0 && value <= limits.rollbackMax;
}

function validLimit(value) {
  return value !== undefined && value >= 0 && value <= limits.limitMax;
}

module.exports = {
  limits,
  splitLine,
  parseInteger,
  validId,
  validName,
  validStart,
  validDuration,
  validPriority,
  validWindow,
  validSteps,
  validLimit,
};
