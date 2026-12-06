const fs = require("fs");
const { splitArgs, parseIntStrict, inRange, validTerm, requireArgc } = require("./parser");
const { newState, findGoal } = require("./store");
const { createSession, putWord, removeGoal, removeSession, removeWord, setGoal } = require("./mutations");
const { undo } = require("./history");
const { queryGoal } = require("./query");
const { rankGoals } = require("./ranking");

function readNumber(token, low, high) {
  const value = parseIntStrict(token);
  if (value === null) {
    return [null, "BAD_INT"];
  }
  if (!inRange(value, low, high)) {
    return [null, "RANGE"];
  }
  return [value, null];
}

function execute(text) {
  const state = newState();
  const history = [];
  const output = [];
  const emit = (line) => output.push(line);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim() === "") {
      continue;
    }
    const args = splitArgs(raw);
    const command = args[0];
    if (command === "QUIT") {
      break;
    }
    if (command === "GOAL") {
      if (!requireArgc(args, 3)) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const [gid, gidErr] = readNumber(args[1], 1, 1000000);
      const [target, targetErr] = readNumber(args[2], 1, 100000);
      if (gidErr || targetErr) {
        emit(`ERR ${gidErr || targetErr}`);
        continue;
      }
      const failure = setGoal(state, history, gid, target);
      emit(failure ? `ERR ${failure}` : `OK GOAL ${gid} ${target}`);
    } else if (command === "SESSION") {
      if (!requireArgc(args, 5)) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const specs = [[1, 1, 1000000], [2, 1, 1000000], [3, 1, 1440], [4, 0, 10000]];
      const values = [];
      let failure = null;
      for (const [index, low, high] of specs) {
        const [value, error] = readNumber(args[index], low, high);
        if (error) {
          failure = error;
          break;
        }
        values.push(value);
      }
      if (failure) {
        emit(`ERR ${failure}`);
        continue;
      }
      const [sid, gid, minutes, day] = values;
      if (!findGoal(state, gid)) {
        emit("ERR NO_GOAL");
        continue;
      }
      failure = createSession(state, history, sid, gid, minutes, day);
      emit(failure ? `ERR ${failure}` : `OK SESSION ${sid} ${gid} ${minutes} ${day}`);
    } else if (command === "WORD") {
      if (!requireArgc(args, 5) || !validTerm(args[3])) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const [wid, widErr] = readNumber(args[1], 1, 1000000);
      const [mastery, masteryErr] = readNumber(args[4], 0, 100);
      const [gid, gidErr] = readNumber(args[2], 1, 1000000);
      if (widErr || masteryErr || gidErr) {
        emit(`ERR ${widErr || masteryErr || gidErr}`);
        continue;
      }
      if (!findGoal(state, gid)) {
        emit("ERR NO_GOAL");
        continue;
      }
      const failure = putWord(state, history, wid, gid, args[3], mastery);
      emit(failure ? `ERR ${failure}` : `OK WORD ${wid} ${gid} ${args[3]} ${mastery}`);
    } else if (command === "DROP") {
      if (!requireArgc(args, 3) || !["G", "S", "W"].includes(args[1])) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const [ident, error] = readNumber(args[2], 1, 1000000);
      if (error) {
        emit(`ERR ${error}`);
        continue;
      }
      const handlers = { G: removeGoal, S: removeSession, W: removeWord };
      const failure = handlers[args[1]](state, history, ident);
      emit(failure ? `ERR ${failure}` : `OK DROP ${args[1]} ${ident}`);
    } else if (command === "UNDO") {
      if (!requireArgc(args, 1)) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const action = undo(history, state);
      emit(action === null ? "ERR EMPTY_HISTORY" : `OK UNDO ${action}`);
    } else if (command === "QUERY") {
      if (!requireArgc(args, 4)) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const [gid, gidErr] = readNumber(args[1], 1, 1000000);
      const [low, lowErr] = readNumber(args[2], 0, 10000);
      const [high, highErr] = readNumber(args[3], 0, 10000);
      if (gidErr || lowErr || highErr) {
        emit(`ERR ${gidErr || lowErr || highErr}`);
        continue;
      }
      if (low > high) {
        emit("ERR RANGE");
        continue;
      }
      if (!findGoal(state, gid)) {
        emit("ERR NO_GOAL");
        continue;
      }
      for (const line of queryGoal(state, gid, low, high)) {
        emit(line);
      }
    } else if (command === "RANK") {
      if (!requireArgc(args, 2)) {
        emit("ERR BAD_ARGS");
        continue;
      }
      const [limit, error] = readNumber(args[1], 1, 1000);
      if (error) {
        emit(`ERR ${error}`);
        continue;
      }
      const rows = rankGoals(state, limit);
      if (!rows.length) {
        emit("RANK 0");
      }
      for (const line of rows) {
        emit(line);
      }
    } else {
      emit("ERR UNKNOWN");
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = execute(input);
  if (output.length) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
