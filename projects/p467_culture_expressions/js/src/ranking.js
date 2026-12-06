"use strict";

const { validForm, parseUint } = require("./parser");

function parseRank(args) {
  if (args.length !== 2) {
    return { form: null, count: null, error: "SYNTAX" };
  }
  const [form, countRaw] = args;
  if (form !== "*" && !validForm(form)) {
    return { form: null, count: null, error: "FORM" };
  }
  const count = parseUint(countRaw);
  if (count === null || count < 1 || count > 200) {
    return { form: null, count: null, error: "RANGE" };
  }
  return { form, count, error: "" };
}

function rankRecords(store, form, count) {
  const selected = [];
  for (let pos = 0; pos < store.records.length; pos += 1) {
    const record = store.records[pos];
    if (form === "*" || record.form === form) {
      selected.push(record);
    }
  }
  selected.sort((left, right) => {
    if (left.rating !== right.rating) {
      return right.rating - left.rating;
    }
    if (left.duration !== right.duration) {
      return left.duration - right.duration;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  return selected.slice(0, count);
}

function formatRank(records) {
  const lines = ["TOP " + String(records.length)];
  for (let pos = 0; pos < records.length; pos += 1) {
    const record = records[pos];
    lines.push(
      "RANK " + String(pos + 1) + " " + record.id + " " + String(record.rating) + " " + String(record.duration)
    );
  }
  return lines;
}

module.exports = { parseRank, rankRecords, formatRank };
