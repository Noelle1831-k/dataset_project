"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const DATE_MAX = 99999999;

function emitError(code) {
  console.log("ERR " + code);
}

function requireArgs(args, count) {
  return args.length === count;
}

function discard(hist, catalog) {
  const restored = hist.undo();
  if (restored !== null) {
    catalog.meetings = restored.meetings;
  }
}

function runLine(command, args, catalog, hist) {
  if (command === "SET") {
    if (!requireArgs(args, 3)) {
      emitError("ARGS");
      return;
    }
    if (!parser.validId(args[0])) {
      emitError("ID");
      return;
    }
    const date = parser.parseInteger(args[1]);
    const rangeError = parser.checkRange(date, 1, DATE_MAX);
    if (rangeError !== null) {
      emitError(rangeError);
      return;
    }
    if (!parser.validTitle(args[2])) {
      emitError("WORD");
      return;
    }
    hist.record(catalog);
    const result = mutations.setMeeting(catalog, args[0], date, args[2]);
    if (result.err !== null) {
      discard(hist, catalog);
      emitError(result.err);
    } else if (result.created) {
      console.log("OK SET " + args[0] + " CREATE");
    } else {
      console.log("OK SET " + args[0] + " UPDATE");
    }
    return;
  }
  if (command === "JOIN") {
    if (!requireArgs(args, 4)) {
      emitError("ARGS");
      return;
    }
    if (!parser.validId(args[0])) {
      emitError("ID");
      return;
    }
    if (!parser.validWord(args[1]) || !parser.validWord(args[2])) {
      emitError("WORD");
      return;
    }
    const weight = parser.parseInteger(args[3]);
    const rangeError = parser.checkRange(weight, 1, 9);
    if (rangeError !== null) {
      emitError(rangeError);
      return;
    }
    hist.record(catalog);
    const result = mutations.joinMeeting(catalog, args[0], args[1], args[2], weight);
    if (result.err !== null) {
      discard(hist, catalog);
      emitError(result.err);
    } else {
      console.log("OK JOIN " + args[0] + " " + args[1] + " " + String(result.count));
    }
    return;
  }
  if (command === "NOTE") {
    if (!requireArgs(args, 4)) {
      emitError("ARGS");
      return;
    }
    if (!parser.validId(args[0])) {
      emitError("ID");
      return;
    }
    if (!parser.validWord(args[1])) {
      emitError("WORD");
      return;
    }
    const minutes = parser.parseInteger(args[2]);
    const duration = parser.parseInteger(args[3]);
    const firstError = parser.checkRange(minutes, 1, 600);
    const secondError = parser.checkRange(duration, 1, 600);
    const rangeError = firstError !== null ? firstError : secondError;
    if (rangeError !== null) {
      emitError(rangeError);
      return;
    }
    hist.record(catalog);
    const result = mutations.addNote(catalog, args[0], args[1], minutes, duration);
    if (result.err !== null) {
      discard(hist, catalog);
      emitError(result.err);
    } else {
      console.log("OK NOTE " + args[0] + " " + args[1] + " " + String(result.count));
    }
    return;
  }
  if (command === "CLOSE") {
    if (!requireArgs(args, 1)) {
      emitError("ARGS");
      return;
    }
    if (!parser.validId(args[0])) {
      emitError("ID");
      return;
    }
    hist.record(catalog);
    const result = mutations.closeMeeting(catalog, args[0], ranking.meetingScore);
    if (result.err !== null) {
      discard(hist, catalog);
      emitError(result.err);
    } else {
      console.log("OK CLOSE " + args[0] + " " + String(result.score));
    }
    return;
  }
  if (command === "LIST") {
    if (!requireArgs(args, 1)) {
      emitError("ARGS");
      return;
    }
    const scope = parser.parseScope(args[0]);
    if (scope === null) {
      emitError("SCOPE");
      return;
    }
    const rows = query.listMeetings(catalog, scope, ranking.meetingScore);
    if (rows.length === 0) {
      console.log("EMPTY");
    }
    for (let index = 0; index < rows.length; index += 1) {
      const row = rows[index];
      console.log("MEETING " + row.id + " " + String(row.date) + " " + row.status + " " + String(row.attendees) + " " + String(row.notes) + " " + String(row.score));
    }
    return;
  }
  if (command === "TOP") {
    if (!requireArgs(args, 1)) {
      emitError("ARGS");
      return;
    }
    const limit = parser.parseInteger(args[0]);
    const rangeError = parser.checkRange(limit, 1, 64);
    if (rangeError !== null) {
      emitError(rangeError);
      return;
    }
    const rows = ranking.topMeetings(catalog, limit);
    if (rows.length === 0) {
      console.log("EMPTY");
    }
    for (let index = 0; index < rows.length; index += 1) {
      console.log("RANK " + String(index + 1) + " " + rows[index].id + " " + String(rows[index].score));
    }
    return;
  }
  if (command === "STATS") {
    if (!requireArgs(args, 2)) {
      emitError("ARGS");
      return;
    }
    const dateFrom = parser.parseInteger(args[0]);
    const dateTo = parser.parseInteger(args[1]);
    const firstError = parser.checkRange(dateFrom, 1, DATE_MAX);
    const secondError = parser.checkRange(dateTo, 1, DATE_MAX);
    const rangeError = firstError !== null ? firstError : secondError;
    if (rangeError !== null) {
      emitError(rangeError);
      return;
    }
    if (dateFrom > dateTo) {
      emitError("RANGE");
      return;
    }
    const result = analytics.computeStats(catalog, dateFrom, dateTo, ranking.meetingScore);
    console.log("STATS " + String(result.count) + " " + String(result.closed) + " " + String(result.attendees) + " " + String(result.notes) + " " + String(result.minutes) + " " + String(result.meanScore));
    return;
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      emitError("ARGS");
      return;
    }
    const restored = hist.undo();
    if (restored === null) {
      emitError("EMPTY_HISTORY");
      return;
    }
    catalog.meetings = restored.meetings;
    console.log("OK UNDO");
    return;
  }
  emitError("UNKNOWN");
}

function runText(text) {
  const catalog = store.newCatalog();
  const hist = new historyModule.History();
  const lines = text.split("\n");
  for (let lineIndex = 0; lineIndex < lines.length; lineIndex += 1) {
    const tokens = parser.tokenize(lines[lineIndex]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "QUIT") {
      if (args.length !== 0) {
        emitError("ARGS");
        continue;
      }
      break;
    }
    runLine(command, args, catalog, hist);
  }
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  runText(input);
}

module.exports = { runText, runLine };
