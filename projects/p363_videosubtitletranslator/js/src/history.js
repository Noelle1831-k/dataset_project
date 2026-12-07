'use strict';

const { fail } = require('./parser');
const {
  MAX_HISTORY,
  exportState,
  restoreState,
  getProject
} = require('./store');

function record(project) {
  project.history.push(exportState(project));
  while (project.history.length > MAX_HISTORY) {
    project.history.shift();
  }
}

function undo(project) {
  if (project.history.length === 0) {
    return false;
  }
  const state = project.history.pop();
  restoreState(project, state);
  return true;
}

function undoCommand(store, tokens) {
  if (tokens.length !== 2) {
    return [fail('SYNTAX')];
  }
  const project = getProject(store, tokens[1]);
  if (project === undefined) {
    return [fail('NO_PROJECT')];
  }
  if (!undo(project)) {
    return [fail('NO_UNDO')];
  }
  return ['OK UNDO ' + project.history.length];
}

module.exports = {
  record,
  undo,
  undoCommand
};
