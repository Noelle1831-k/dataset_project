"use strict";

const parser = require("./parser");

function compareNames(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function rankRecords(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const metric = args[0];
  const k = parser.parseInteger(args[1]);
  if (metric !== "score" && metric !== "name") {
    return ["ERR ARGS"];
  }
  if (!parser.inRange(k, 1, 10000)) {
    return ["ERR VALUE"];
  }
  const records = store.allRecords();
  if (metric === "score") {
    records.sort((a, b) => {
      const byScore = b.score - a.score;
      if (byScore !== 0) {
        return byScore;
      }
      const byName = compareNames(a.name, b.name);
      return byName !== 0 ? byName : a.id - b.id;
    });
  } else {
    records.sort((a, b) => {
      const byName = compareNames(a.name, b.name);
      if (byName !== 0) {
        return byName;
      }
      const byScore = b.score - a.score;
      return byScore !== 0 ? byScore : a.id - b.id;
    });
  }
  const limit = Math.min(k, records.length);
  const lines = [];
  for (let index = 0; index < limit; index += 1) {
    const record = records[index];
    lines.push("RANK " + (index + 1) + " " + record.id + " " +
      record.name + " " + record.score);
  }
  lines.push("COUNT " + limit);
  return lines;
}

module.exports = { compareNames, rankRecords };
