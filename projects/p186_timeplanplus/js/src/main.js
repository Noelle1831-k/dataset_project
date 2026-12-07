'use strict';

const fs = require('fs');
const mutations = require('./mutations');
const history = require('./history');
const analytics = require('./analytics');
const { splitLine, parseBounded } = require('./parser');
const { newState, restoreState } = require('./store');

const MUTATING = ['ADD_TASK', 'UPD_TASK', 'DEL_TASK', 'LOG', 'HABIT'];

function invalidArity() {
  return 'ERR BAD_ARGS';
}

function commandPlan(state, args) {
  if (args.length !== 1) {
    return invalidArity();
  }
  const parsed = parseBounded(args[0], 1, 100000);
  if (parsed.code !== null) {
    return 'ERR ' + parsed.code;
  }
  return analytics.formatPlan(state, parsed.value);
}

function commandTop(state, args) {
  if (args.length !== 1) {
    return invalidArity();
  }
  const parsed = parseBounded(args[0], 1, 1000);
  if (parsed.code !== null) {
    return 'ERR ' + parsed.code;
  }
  return analytics.formatTop(state, parsed.value);
}

function commandStats(state, args) {
  if (args.length !== 0) {
    return invalidArity();
  }
  return analytics.formatStats(state);
}

function commandUndo(state, args) {
  if (args.length !== 0) {
    return invalidArity();
  }
  return history.doUndo(state);
}

function commandRedo(state, args) {
  if (args.length !== 0) {
    return invalidArity();
  }
  return history.doRedo(state);
}

const HANDLERS = {
  ADD_TASK: mutations.doAdd,
  UPD_TASK: mutations.doUpd,
  DEL_TASK: mutations.doDel,
  LOG: mutations.doLog,
  HABIT: mutations.doHabit,
  PLAN: commandPlan,
  TOP: commandTop,
  STATS: commandStats,
  UNDO: commandUndo,
  REDO: commandRedo,
};

function runCommand(state, tokens) {
  const verb = tokens[0];
  const handler = HANDLERS[verb];
  if (handler === undefined) {
    return 'ERR BAD_CMD';
  }
  const args = tokens.slice(1);
  const mutating = MUTATING.indexOf(verb) >= 0;
  if (mutating) {
    history.pushSnapshot(state);
  }
  let output;
  try {
    output = handler(state, args);
  } catch (failure) {
    output = invalidArity();
  }
  if (mutating && output.startsWith('ERR')) {
    const snapshot = state.undo.pop();
    restoreState(state, snapshot);
  } else if (mutating) {
    state.redo.length = 0;
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, 'utf8');
  const lines = input.split('\n');
  const state = newState();
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = splitLine(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === 'QUIT') {
      if (tokens.length !== 1) {
        process.stdout.write(invalidArity() + '\n');
        continue;
      }
      break;
    }
    const output = runCommand(state, tokens);
    process.stdout.write(output + '\n');
  }
  return 0;
}

process.exitCode = main();

module.exports = { runCommand, main };
