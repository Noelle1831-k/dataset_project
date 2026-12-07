"use strict";

const parser = require("./parser");
const store = require("./store");

function orderKey(race) {
  return [race.time, race.seq];
}

function compareOrder(a, b) {
  if (a.time !== b.time) {
    return a.time - b.time;
  }
  return a.seq - b.seq;
}

function collect(engine, trackId, minScore) {
  const rows = [];
  for (let i = 0; i < engine.races.length; i += 1) {
    const race = engine.races[i];
    if (race.track !== trackId) {
      continue;
    }
    if (race.score < minScore) {
      continue;
    }
    rows.push(race);
  }
  rows.sort(compareOrder);
  return rows;
}

function formatRow(race) {
  return (
    race.id +
    " " +
    race.car +
    " " +
    race.track +
    " " +
    race.time +
    " " +
    race.score +
    " " +
    race.gears.length
  );
}

function listCommand(engine, tokens) {
  if (tokens.length < 3) {
    throw new parser.CliError("BAD_ARG");
  }
  if (tokens.length > 4) {
    throw new parser.CliError("EXTRA_ARGS");
  }
  const trackId = parser.requireId(tokens[1], "BAD_ID");
  if (store.findTrack(engine, trackId) === undefined) {
    throw new parser.CliError("NO_TRACK");
  }
  let minScore = 0;
  if (tokens.length === 4) {
    minScore = parser.parseIntStrict(tokens[3], 0, 1000000, "BAD_ARG");
  }
  const rows = collect(engine, trackId, minScore);
  const lines = ["LIST " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatRow(rows[i]));
  }
  return lines;
}

module.exports = { orderKey, compareOrder, collect, formatRow, listCommand };
