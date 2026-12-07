"use strict";

const syntax = require("./parser.js");

function failure(code) {
  return ["ERR " + code];
}

function commandVar(store, history, args) {
  if (args.length !== 2) {
    return failure("SYNTAX");
  }
  const name = args[0];
  const group = args[1];
  if (!syntax.isName(name) || !syntax.isName(group)) {
    return failure("NAME");
  }
  if (store.lookup(name) !== null) {
    return failure("EXISTS");
  }
  history.record("VAR", store);
  store.create(name, group);
  return ["OK VAR " + name + " " + group];
}

function commandAdd(store, history, args) {
  if (args.length !== 3) {
    return failure("SYNTAX");
  }
  const name = args[0];
  const index = syntax.parseIndex(args[1]);
  const value = syntax.parseValue(args[2]);
  if (index === null || value === null) {
    return failure("RANGE");
  }
  const variable = store.lookup(name);
  if (variable === null) {
    return failure("NOENT");
  }
  const replaced = variable.findSample(index) >= 0;
  if (!replaced && variable.count() >= syntax.SAMPLE_CAP) {
    return failure("CAP");
  }
  history.record("ADD", store);
  if (!variable.putSample(index, value)) {
    return failure("CAP");
  }
  return ["OK ADD " + name + " " + index + " " + value + " n=" + variable.count()];
}

function commandDel(store, history, args) {
  if (args.length !== 2) {
    return failure("SYNTAX");
  }
  const name = args[0];
  const index = syntax.parseIndex(args[1]);
  if (index === null) {
    return failure("RANGE");
  }
  const variable = store.lookup(name);
  if (variable === null) {
    return failure("NOENT");
  }
  if (variable.findSample(index) < 0) {
    return failure("NOENT");
  }
  history.record("DEL", store);
  variable.dropSample(index);
  return ["OK DEL " + name + " " + index + " n=" + variable.count()];
}

function commandUndo(store, history, args) {
  if (args.length !== 0) {
    return failure("SYNTAX");
  }
  const undone = history.undo(store);
  if (undone === null) {
    return failure("EMPTY");
  }
  return ["UNDO " + undone];
}

module.exports = {
  failure,
  commandVar,
  commandAdd,
  commandDel,
  commandUndo,
};
