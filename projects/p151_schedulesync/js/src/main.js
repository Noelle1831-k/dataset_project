"use strict";

const fs = require("fs");
const { tokenize, parseAdd, parseUpdate, parseWindow, parseNonNeg,
  parsePositive, parsePriority } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addTask, updateTask, deleteTask, rollback } = require("./mutations");
const { query } = require("./query");
const { ranking } = require("./ranking");
const { report } = require("./analytics");

function emit(line) {
  console.log(line);
}

function runTaskCommand(tokens, store, history) {
  if (tokens.length < 2) {
    emit("ERR SYNTAX");
    return;
  }
  const action = tokens[1];
  let result = null;
  if (action === "ADD") {
    const values = parseAdd(tokens.slice(2));
    if (values === null) {
      emit("ERR ARG");
      return;
    }
    result = addTask(store, history, values);
  } else if (action === "UPDATE") {
    const values = parseUpdate(tokens.slice(2));
    if (values === null) {
      emit("ERR ARG");
      return;
    }
    result = updateTask(store, history, values);
  } else if (action === "DEL") {
    if (tokens.length !== 3) {
      emit("ERR SYNTAX");
      return;
    }
    const ident = parsePositive(tokens[2]);
    if (ident === null) {
      emit("ERR ARG");
      return;
    }
    result = deleteTask(store, history, ident);
  } else {
    emit("ERR SYNTAX");
    return;
  }
  if (result[0] === "ERR") {
    emit("ERR " + result[1]);
  } else {
    emit("OK " + result[1] + " " + result[2]);
  }
}

function dispatch(tokens, store, history) {
  const command = tokens[0];
  if (command === "TASK") {
    runTaskCommand(tokens, store, history);
  } else if (command === "UNDO") {
    if (tokens.length !== 1) {
      emit("ERR SYNTAX");
      return;
    }
    const result = rollback(store, history);
    if (result[0] === "ERR") {
      emit("ERR " + result[1]);
    } else {
      emit("OK UNDO " + result[2] + " " + result[3]);
    }
  } else if (command === "QUERY") {
    if (tokens.length !== 3 && tokens.length !== 4) {
      emit("ERR SYNTAX");
      return;
    }
    const range = parseWindow(tokens.slice(1, 3));
    let minimum = null;
    if (tokens.length === 4) {
      minimum = parsePriority(tokens[3]);
    }
    if (range === null || (tokens.length === 4 && minimum === null)) {
      emit("ERR ARG");
      return;
    }
    for (const line of query(store, range.begin, range.end, minimum)) {
      emit(line);
    }
  } else if (command === "RANK") {
    if (tokens.length !== 2) {
      emit("ERR SYNTAX");
      return;
    }
    const limit = parseNonNeg(tokens[1]);
    if (limit === null) {
      emit("ERR ARG");
      return;
    }
    for (const line of ranking(store, limit)) {
      emit(line);
    }
  } else if (command === "REPORT") {
    if (tokens.length !== 3) {
      emit("ERR SYNTAX");
      return;
    }
    const range = parseWindow(tokens.slice(1));
    if (range === null) {
      emit("ERR ARG");
      return;
    }
    emit(report(store, range.begin, range.end));
  } else {
    emit("ERR SYNTAX");
  }
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens === null) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      emit("ERR SYNTAX");
      continue;
    }
    dispatch(tokens, store, history);
  }
}

run();
