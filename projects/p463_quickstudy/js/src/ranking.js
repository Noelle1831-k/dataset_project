"use strict";

const parser = require("./parser");
const store = require("./store");

function score(record) {
  const bonus = Math.floor((600 - record.minutes) / 10);
  return record.rating * 100 + bonus;
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rankedRecords() {
  const records = store.state.items.slice();
  records.sort((left, right) => {
    const diff = score(right) - score(left);
    if (diff !== 0) {
      return diff;
    }
    return compareIds(left, right);
  });
  return records;
}

function top(payload) {
  const limit = parser.parseInteger(payload);
  if (limit === null || limit < 1 || limit > 100) {
    return ["ERR INVALID_LIMIT"];
  }
  const records = rankedRecords();
  const count = Math.min(limit, records.length);
  const lines = ["TOP " + count];
  for (let index = 0; index < count; index += 1) {
    const record = records[index];
    lines.push("R " + (index + 1) + "|" + record.id + "|" + score(record));
  }
  return lines;
}

function planCompare(left, right) {
  const crossLeft = left.rating * right.minutes;
  const crossRight = right.rating * left.minutes;
  if (crossLeft > crossRight) {
    return -1;
  }
  if (crossLeft < crossRight) {
    return 1;
  }
  if (left.rating !== right.rating) {
    return left.rating > right.rating ? -1 : 1;
  }
  if (left.minutes !== right.minutes) {
    return left.minutes < right.minutes ? -1 : 1;
  }
  return compareIds(left, right);
}

function plan(payload) {
  const fields = parser.splitFields(payload);
  if (fields.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!parser.validCategory(fields[0])) {
    return ["ERR INVALID_CATEGORY"];
  }
  const category = fields[0].toLowerCase();
  const budget = parser.parseInteger(fields[1]);
  if (budget === null || budget < 1 || budget > 10000) {
    return ["ERR INVALID_BUDGET"];
  }
  const candidates = store.state.items.filter((record) => record.category === category);
  candidates.sort(planCompare);
  const selected = [];
  let remaining = budget;
  let totalMinutes = 0;
  let totalRating = 0;
  for (const record of candidates) {
    if (record.minutes <= remaining) {
      selected.push(record);
      remaining -= record.minutes;
      totalMinutes += record.minutes;
      totalRating += record.rating;
    }
  }
  const header = "PLAN " + category + "|" + selected.length;
  const lines = [header + "|" + totalMinutes + "|" + totalRating];
  for (const record of selected) {
    lines.push("P " + record.id + "|" + record.minutes + "|" + record.rating);
  }
  return lines;
}

module.exports = { score, rankedRecords, top, planCompare, plan };
