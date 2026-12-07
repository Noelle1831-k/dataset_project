'use strict';

const fs = require('fs');
const { tokenize } = require('./parser');
const { createStore } = require('./store');
const {
  newProject,
  addCue,
  setTranslation,
  deleteCue
} = require('./mutations');
const { undoCommand } = require('./history');
const { view } = require('./query');
const { stats } = require('./analytics');

function dispatch(store, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === 'NEW') {
    return newProject(store, tokens);
  }
  if (command === 'CUE') {
    return addCue(store, tokens);
  }
  if (command === 'TR') {
    return setTranslation(store, tokens);
  }
  if (command === 'DEL') {
    return deleteCue(store, tokens);
  }
  if (command === 'VIEW') {
    return view(store, tokens);
  }
  if (command === 'STATS') {
    return stats(store, tokens);
  }
  if (command === 'UNDO') {
    return undoCommand(store, tokens);
  }
  return ['ERR SYNTAX'];
}

function run() {
  const input = fs.readFileSync(0, 'utf8');
  const lines = input.split(/\r\n|\r|\n/);
  const store = createStore();
  const output = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === 'QUIT') {
      break;
    }
    for (const response of dispatch(store, tokens)) {
      output.push(response);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join('\n') + '\n');
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = {
  dispatch,
  run
};
