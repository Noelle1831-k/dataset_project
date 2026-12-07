"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const { Store } = require("./store");

function validated(args, count) {
  if (args.length !== count) {
    return { values: null, error: "ERR SYNTAX" };
  }
  const values = parser.parseIntegers(args);
  if (values === null) {
    return { values: null, error: "ERR TYPE" };
  }
  return { values, error: null };
}

function handleAdd(store, undoLog, args) {
  const check = validated(args, 4);
  if (check.error !== null) {
    return check.error;
  }
  const [exerciseId, note, interval, difficulty] = check.values;
  if (!parser.inRange(exerciseId, 1, 999999) || !parser.inRange(note, 0, 11)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(interval, 1, 12) || !parser.inRange(difficulty, 1, 5)) {
    return "ERR RANGE";
  }
  return mutations.addExercise(store, undoLog, exerciseId, note, interval, difficulty);
}

function handleAnswer(store, undoLog, args) {
  const check = validated(args, 2);
  if (check.error !== null) {
    return check.error;
  }
  const [exerciseId, pitch] = check.values;
  if (!parser.inRange(exerciseId, 1, 999999) || !parser.inRange(pitch, 0, 11)) {
    return "ERR RANGE";
  }
  return mutations.answerExercise(store, undoLog, exerciseId, pitch);
}

function handleUpdate(store, undoLog, args) {
  const check = validated(args, 4);
  if (check.error !== null) {
    return check.error;
  }
  const [exerciseId, note, interval, difficulty] = check.values;
  if (!parser.inRange(exerciseId, 1, 999999) || !parser.inRange(note, 0, 11)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(interval, 1, 12) || !parser.inRange(difficulty, 1, 5)) {
    return "ERR RANGE";
  }
  return mutations.updateExercise(store, undoLog, exerciseId, note, interval, difficulty);
}

function handleDelete(store, undoLog, args) {
  const check = validated(args, 1);
  if (check.error !== null) {
    return check.error;
  }
  if (!parser.inRange(check.values[0], 1, 999999)) {
    return "ERR RANGE";
  }
  return mutations.deleteExercise(store, undoLog, check.values[0]);
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const undoLog = [];
  const lines = input.split("\n");
  for (const line of lines) {
    const parsed = parser.splitCommand(line);
    if (parsed === null) {
      continue;
    }
    const command = parsed.command;
    const args = parsed.args;
    if (command === "QUIT") {
      break;
    }
    let output;
    if (command === "ADD") {
      output = handleAdd(store, undoLog, args);
    } else if (command === "ANSWER") {
      output = handleAnswer(store, undoLog, args);
    } else if (command === "UPDATE") {
      output = handleUpdate(store, undoLog, args);
    } else if (command === "DELETE") {
      output = handleDelete(store, undoLog, args);
    } else if (command === "UNDO") {
      if (args.length > 0) {
        output = "ERR SYNTAX";
      } else if (!history.undo(store, undoLog)) {
        output = "ERR EMPTY_HISTORY";
      } else {
        output = "OK UNDO";
      }
    } else if (command === "RANK") {
      const check = validated(args, 3);
      if (check.error !== null) {
        output = check.error;
      } else {
        const [low, high, limit] = check.values;
        const valid = parser.inRange(low, 1, 5) && parser.inRange(high, 1, 5)
          && parser.inRange(limit, 0, 100000) && low <= high;
        if (!valid) {
          output = "ERR RANGE";
        } else {
          const rows = ranking.ranked(store, low, high, limit);
          console.log(`RANK ${rows.length}`);
          for (const item of rows) {
            console.log(analytics.formatRankRow(item));
          }
          continue;
        }
      }
    } else if (command === "STATS") {
      output = args.length === 0 ? analytics.statsLine(store) : "ERR SYNTAX";
    } else {
      output = "ERR SYNTAX";
    }
    console.log(output);
  }
}

run();
