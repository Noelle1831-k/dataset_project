"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function formatRow(record) {
  return `ROW ${record.rid} ${record.name} ${record.n} ${record.ops} ${record.space} ` +
    `${ranking.scoreOf(record)} ${ranking.gradeOf(record)} ${ranking.bandOf(record)}`;
}

function cmdQuery(table, args) {
  if (args.length !== 3) {
    console.log("ERR SYNTAX");
    return;
  }
  const field = args[0];
  if (field !== "score" && parser.fieldOf(field) === null) {
    console.log("ERR ARG");
    return;
  }
  const low = parser.parseInteger(args[1]);
  const high = parser.parseInteger(args[2]);
  if (low === null || high === null) {
    console.log("ERR ARG");
    return;
  }
  if (low > high) {
    console.log("ERR RANGE");
    return;
  }
  const matched = [];
  const rows = table.ordered();
  let index = 0;
  while (index < rows.length) {
    const record = rows[index];
    const value = ranking.metricValue(record, field);
    if (value >= low && value <= high) {
      matched.push(record);
    }
    index += 1;
  }
  console.log(`COUNT ${matched.length}`);
  for (const record of matched) {
    console.log(formatRow(record));
  }
}

module.exports = { formatRow, cmdQuery };
