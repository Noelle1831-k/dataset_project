"use strict";

const { isId, parseStatus } = require("./parser");

function cmdQuery(tokens, store, hist) {
  const extra = tokens.length - 1;
  if (extra !== 1 && extra !== 2) {
    return ["ERR ARG_COUNT"];
  }
  const sport = tokens[1];
  if (!isId(sport)) {
    return ["ERR BAD_ID"];
  }
  let status = "ALL";
  if (extra === 2) {
    status = parseStatus(tokens[2]);
    if (status === null) {
      return ["ERR BAD_STATUS"];
    }
  }
  const rows = [];
  for (const fid of store.fixtureIdsSorted()) {
    const fixture = store.fixtures[fid];
    if (fixture.sport !== sport) {
      continue;
    }
    if (status === "PENDING" && fixture.evaluated) {
      continue;
    }
    if (status === "EVALUATED" && !fixture.evaluated) {
      continue;
    }
    const flag = fixture.evaluated ? "E" : "P";
    const pick = fixture.hasPred ? fixture.pick : "DASH";
    const actual = fixture.evaluated ? fixture.actual : "DASH";
    rows.push("FIX " + fid + " " + fixture.home + " " + fixture.away + " " + flag + " " + pick + " " + actual);
  }
  const lines = ["QUERY " + rows.length];
  for (const row of rows) {
    lines.push(row);
  }
  return lines;
}

module.exports = { cmdQuery };
