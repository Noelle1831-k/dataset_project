'use strict';

const fs = require('fs');
const parser = require('./parser');
const store = require('./store');
const mutations = require('./mutations');
const history = require('./history');
const query = require('./query');
const analytics = require('./analytics');

function handleInit(state, tokens) {
  if (tokens.length !== 3) {
    return [parser.commandError('ARGS')];
  }
  const width = parser.parseInteger(tokens[1]);
  const height = parser.parseInteger(tokens[2]);
  if (width === null || height === null) {
    return [parser.commandError('ARGS')];
  }
  if (width < 1 || width > 40 || height < 1 || height > 40) {
    return [parser.commandError('RANGE')];
  }
  store.resetState(state, width, height);
  return ['OK INIT ' + width + ' ' + height];
}

function handleAdd(state, tokens) {
  if (tokens.length !== 4) {
    return [parser.commandError('ARGS')];
  }
  if (!parser.validId(tokens[1])) {
    return [parser.commandError('ID')];
  }
  if (!parser.validShape(tokens[2])) {
    return [parser.commandError('SHAPE')];
  }
  const size = parser.parseInteger(tokens[3]);
  if (size === null) {
    return [parser.commandError('ARGS')];
  }
  return [mutations.handleAdd(state, tokens[1], tokens[2], size)];
}

function handlePlace(state, tokens) {
  if (tokens.length !== 5) {
    return [parser.commandError('ARGS')];
  }
  const x = parser.parseInteger(tokens[2]);
  const y = parser.parseInteger(tokens[3]);
  const rot = parser.parseInteger(tokens[4]);
  if (x === null || y === null || rot === null) {
    return [parser.commandError('ARGS')];
  }
  return [mutations.handlePlace(state, tokens[1], x, y, rot)];
}

function handleRemove(state, tokens) {
  if (tokens.length !== 2) {
    return [parser.commandError('ARGS')];
  }
  return [mutations.handleRemove(state, tokens[1])];
}

function handleUndo(state, tokens) {
  if (tokens.length > 2) {
    return [parser.commandError('ARGS')];
  }
  let count = 1;
  if (tokens.length === 2) {
    count = parser.parseInteger(tokens[1]);
    if (count === null) {
      return [parser.commandError('ARGS')];
    }
  }
  if (count < 1) {
    return [parser.commandError('RANGE')];
  }
  const done = history.undoMany(state, count);
  return ['OK UNDO ' + done];
}

function handleQuery(state, tokens) {
  if (tokens.length < 2) {
    return [parser.commandError('ARGS')];
  }
  const topic = tokens[1];
  if (topic === 'BOARD') {
    if (tokens.length !== 2) {
      return [parser.commandError('ARGS')];
    }
    return query.queryBoard(state);
  }
  if (topic === 'PIECE') {
    if (tokens.length !== 3) {
      return [parser.commandError('ARGS')];
    }
    return query.queryPiece(state, tokens[2]);
  }
  if (topic === 'FREE') {
    if (tokens.length !== 2) {
      return [parser.commandError('ARGS')];
    }
    return query.queryFree(state);
  }
  if (topic === 'TOP') {
    if (tokens.length !== 3) {
      return [parser.commandError('ARGS')];
    }
    const limit = parser.parseInteger(tokens[2]);
    if (limit === null) {
      return [parser.commandError('ARGS')];
    }
    if (limit < 1) {
      return [parser.commandError('RANGE')];
    }
    return query.queryTop(state, limit);
  }
  if (topic === 'HINT') {
    if (tokens.length !== 2) {
      return [parser.commandError('ARGS')];
    }
    return query.queryHint(state);
  }
  return [parser.commandError('CMD')];
}

function execute(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  if (command === 'QUIT') {
    if (tokens.length !== 1) {
      return [parser.commandError('ARGS')];
    }
    return null;
  }
  if (command === 'INIT') {
    return handleInit(state, tokens);
  }
  if (!state.initialized) {
    return [parser.commandError('STATE')];
  }
  if (command === 'ADD') {
    return handleAdd(state, tokens);
  }
  if (command === 'PLACE') {
    return handlePlace(state, tokens);
  }
  if (command === 'REMOVE') {
    return handleRemove(state, tokens);
  }
  if (command === 'UNDO') {
    return handleUndo(state, tokens);
  }
  if (command === 'QUERY') {
    return handleQuery(state, tokens);
  }
  if (command === 'STATS') {
    if (tokens.length !== 1) {
      return [parser.commandError('ARGS')];
    }
    return [analytics.statsLine(state)];
  }
  return [parser.commandError('CMD')];
}

function main() {
  const state = store.createState();
  const data = fs.readFileSync(0, 'utf8');
  const lines = data.split(/\r?\n/);
  for (const line of lines) {
    const result = execute(state, line);
    if (result === null) {
      break;
    }
    for (const output of result) {
      process.stdout.write(output + '\n');
    }
  }
}

main();
