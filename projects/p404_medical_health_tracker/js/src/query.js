"use strict";

const { parseDate } = require("./parser");

function formatRecord(record) {
  return "REC " + record.id + " " + record.date + " " + record.steps +
    " " + record.sleep + " " + record.calories + " " + record.stress +
    " " + record.score();
}

function selectRange(state, start, end) {
  const chosen = [];
  for (const record of state.allRecords()) {
    if (record.date < start || record.date > end) {
      continue;
    }
    chosen.push(record);
  }
  chosen.sort((left, right) => {
    if (left.date !== right.date) {
      return left.date - right.date;
    }
    return left.id - right.id;
  });
  return chosen;
}

function cmdList(state, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const start = parseDate(args[0]);
  const end = parseDate(args[1]);
  if (start === null || end === null) {
    return ["ERR DATE"];
  }
  if (start > end) {
    return ["ERR RANGE"];
  }
  const rows = selectRange(state, start, end);
  const lines = ["LIST " + rows.length];
  for (const record of rows) {
    lines.push(formatRecord(record));
  }
  return lines;
}

module.exports = { formatRecord, selectRange, cmdList };
