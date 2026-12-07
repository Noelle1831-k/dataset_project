"use strict";

const fs = require("fs");
const { splitLine, parseInteger, parseRole, parseCommand, isAll } = require("./parser");
const { createState, deployedCount } = require("./store");
const { initialize, recruit, dismiss, deploy } = require("./mutations");
const { History } = require("./history");
const { rankRows, unitScore } = require("./ranking");
const { statsLine, battle } = require("./analytics");

function emit(text) {
  console.log(text);
}

function handleRank(tokens, state) {
  if (tokens.length < 2 || tokens.length > 4) {
    emit("ERR ARGS");
    return;
  }
  const limit = parseInteger(tokens[1], 0, 32);
  if (limit === null) {
    emit("ERR ARGS");
    return;
  }
  let role = null;
  let minPower = 0;
  if (tokens.length >= 3) {
    if (!isAll(tokens[2])) {
      role = parseRole(tokens[2]);
      if (role === null) {
        emit("ERR ROLE");
        return;
      }
    }
  }
  if (tokens.length === 4) {
    minPower = parseInteger(tokens[3], 0, 500);
    if (minPower === null) {
      emit("ERR ARGS");
      return;
    }
  }
  const rows = rankRows(state, limit, role, minPower);
  emit(`RANK ${rows.length}`);
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    emit(`${row[0]} ${row[1]} ${row[2]} ${row[3]}`);
  }
}

function handle(tokens, state, history) {
  const command = parseCommand(tokens[0]);
  if (command === "QUIT") {
    return false;
  }
  if (command === "INIT") {
    if (tokens.length !== 1) {
      emit("ERR ARGS");
    } else {
      initialize(state);
      history.clear();
      emit("OK INIT");
    }
    return true;
  }
  if (command === "RECRUIT") {
    if (tokens.length !== 6) {
      emit("ERR ARGS");
    } else {
      const uid = parseInteger(tokens[1], 1, 9999);
      const role = parseRole(tokens[2]);
      const power = parseInteger(tokens[3], 1, 500);
      const armor = parseInteger(tokens[4], 0, 300);
      const hp = parseInteger(tokens[5], 20, 2000);
      if (uid === null || power === null || armor === null || hp === null) {
        emit("ERR ARGS");
      } else if (role === null) {
        emit("ERR ROLE");
      } else {
        const result = recruit(state, uid, role, power, armor, hp);
        if (result[0] === "OK") {
          history.record("RECRUIT", uid);
          emit(`OK RECRUIT ${uid} ${unitScore(result[2])}`);
        } else {
          emit(`ERR ${result[1]}`);
        }
      }
    }
    return true;
  }
  if (command === "DISMISS") {
    if (tokens.length !== 2) {
      emit("ERR ARGS");
    } else {
      const uid = parseInteger(tokens[1], 1, 9999);
      if (uid === null) {
        emit("ERR ARGS");
      } else {
        const result = dismiss(state, uid);
        if (result[0] === "OK") {
          history.record("DISMISS", result[2]);
          emit(`OK DISMISS ${uid}`);
        } else {
          emit(`ERR ${result[1]}`);
        }
      }
    }
    return true;
  }
  if (command === "DEPLOY") {
    if (tokens.length !== 2) {
      emit("ERR ARGS");
    } else {
      const uid = parseInteger(tokens[1], 1, 9999);
      if (uid === null) {
        emit("ERR ARGS");
      } else {
        const result = deploy(state, uid);
        if (result[0] === "OK") {
          history.record("DEPLOY", uid);
          emit(`OK DEPLOY ${uid} ${deployedCount(state)}`);
        } else {
          emit(`ERR ${result[1]}`);
        }
      }
    }
    return true;
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      emit("ERR ARGS");
    } else {
      const result = history.undo(state);
      if (result === null) {
        emit("ERR NO_HISTORY");
      } else {
        emit(`OK UNDO ${result[0]} ${result[1]}`);
      }
    }
    return true;
  }
  if (command === "BATTLE") {
    if (tokens.length !== 4) {
      emit("ERR ARGS");
      return true;
    }
    const power = parseInteger(tokens[1], -1000000, 1000000);
    const armor = parseInteger(tokens[2], -1000000, 1000000);
    const hp = parseInteger(tokens[3], -1000000, 1000000);
    if (power === null || armor === null || hp === null) {
      emit("ERR ARGS");
    } else if (power < 1 || power > 9999 || armor < 0 || armor > 9999 || hp < 1 || hp > 99999) {
      emit("ERR BATTLE_RANGE");
    } else {
      const result = battle(state, power, armor, hp);
      if (result === null) {
        emit("ERR NO_SQUAD");
      } else if (result[0]) {
        emit(`BATTLE WIN ${result[1]} ${result[2]}`);
      } else {
        emit(`BATTLE LOSE ${result[1]} ${result[2]}`);
      }
    }
    return true;
  }
  if (command === "RANK") {
    handleRank(tokens, state);
    return true;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      emit("ERR ARGS");
    } else {
      emit(statsLine(state));
    }
    return true;
  }
  emit("ERR UNKNOWN");
  return true;
}

function main() {
  const state = createState();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitLine(lines[i]);
    if (tokens === null) {
      continue;
    }
    if (!handle(tokens, state, history)) {
      break;
    }
  }
}

main();
