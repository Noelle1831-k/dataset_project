"use strict";

const parser = require("./parser");

function compareRank(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.time !== b.time) {
    return a.time - b.time;
  }
  return a.seq - b.seq;
}

function ranked(engine) {
  const rows = engine.races.slice();
  rows.sort(compareRank);
  return rows;
}

function topCommand(engine, tokens) {
  if (tokens.length < 2) {
    throw new parser.CliError("NO_ARGS");
  }
  if (tokens.length > 2) {
    throw new parser.CliError("EXTRA_ARGS");
  }
  const k = parser.parseIntStrict(tokens[1], 1, 50, "BAD_ARG");
  const rows = ranked(engine);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = ["TOP " + limit];
  for (let i = 0; i < limit; i += 1) {
    const race = rows[i];
    lines.push(
      i + 1 + " " + race.id + " " + race.car + " " + race.track + " " + race.time + " " + race.score
    );
  }
  return lines;
}

module.exports = { compareRank, ranked, topCommand };
