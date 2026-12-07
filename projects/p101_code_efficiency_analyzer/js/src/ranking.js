"use strict";

const parser = require("./parser");

function workPerElement(record) {
  return Math.floor((record.ops * 1000) / record.n);
}

function spacePerElement(record) {
  return Math.floor((record.space * 1000) / record.n);
}

function timePoints(record) {
  return 10000 - Math.min(10000, workPerElement(record));
}

function spacePoints(record) {
  return 10000 - Math.min(10000, spacePerElement(record));
}

function scoreOf(record) {
  return Math.floor((timePoints(record) * 6 + spacePoints(record) * 4) / 10);
}

function gradeOf(record) {
  const score = scoreOf(record);
  if (score >= 8500) {
    return "A";
  }
  if (score >= 7000) {
    return "B";
  }
  if (score >= 5000) {
    return "C";
  }
  if (score >= 2500) {
    return "D";
  }
  return "E";
}

function bandOf(record) {
  const n = record.n;
  const ops = record.ops;
  if (ops <= n + 8) {
    return "CONST";
  }
  if (ops <= 4 * n + 16) {
    return "LINEAR";
  }
  if (ops <= 64 * n + 64) {
    return "NLOGN";
  }
  if (ops <= n * n) {
    return "QUADRATIC";
  }
  return "EXPONENTIAL";
}

function metricValue(record, field) {
  if (field === "score") {
    return scoreOf(record);
  }
  return record.get(field);
}

function cmdRank(table, args) {
  if (args.length < 1 || args.length > 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const k = parser.parseInteger(args[0]);
  if (k === null || k <= 0) {
    console.log("ERR RANGE");
    return;
  }
  let field = "score";
  if (args.length === 2) {
    field = args[1];
    if (field !== "score" && parser.fieldOf(field) === null) {
      console.log("ERR ARG");
      return;
    }
  }
  const items = table.items.slice().sort((left, right) => {
    const leftValue = metricValue(left, field);
    const rightValue = metricValue(right, field);
    if (leftValue !== rightValue) {
      return rightValue - leftValue;
    }
    if (left.ops !== right.ops) {
      return left.ops - right.ops;
    }
    if (left.rid < right.rid) {
      return -1;
    }
    if (left.rid > right.rid) {
      return 1;
    }
    return 0;
  });
  const take = Math.min(k, items.length);
  console.log(`RANK ${take}`);
  let pos = 0;
  while (pos < take) {
    const record = items[pos];
    const value = metricValue(record, field);
    console.log(`R ${pos + 1} ${record.rid} ${value} ${scoreOf(record)} ${gradeOf(record)}`);
    pos += 1;
  }
}

module.exports = {
  workPerElement,
  spacePerElement,
  timePoints,
  spacePoints,
  scoreOf,
  gradeOf,
  bandOf,
  metricValue,
  cmdRank,
};
