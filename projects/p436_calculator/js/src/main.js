'use strict';

const fs = require('fs');

const { tokenize, isComment, parseBound } = require('./parser');
const { Store } = require('./store');
const { History } = require('./history');
const { cmdSet, cmdDel, cmdCalc, cmdConv } = require('./mutations');
const { historyWindow, describe } = require('./query');
const { rankLines } = require('./ranking');
const analytics = require('./analytics');

function handleHist(hist, args) {
  if (args.length > 1) {
    return ['ERR ARG HIST'];
  }
  let limit = hist.size();
  if (args.length === 1) {
    const parsed = parseBound(args[0], 0, 100000);
    if (!parsed.ok) {
      return ['ERR BADARG ' + args[0]];
    }
    limit = parsed.value;
  }
  const entries = historyWindow(hist, limit);
  const lines = ['OK HIST ' + String(entries.length)];
  describe(entries).forEach((line) => lines.push(line));
  return lines;
}

function handleStats(store, args) {
  if (args.length > 1) {
    return ['ERR ARG STATS'];
  }
  let top = -1;
  if (args.length === 1) {
    const parsed = parseBound(args[0], 0, 100);
    if (!parsed.ok) {
      return ['ERR BADARG ' + args[0]];
    }
    top = parsed.value;
  }
  const stats = analytics.summary(store);
  const lines = [analytics.formatStats(stats)];
  if (top >= 0) {
    rankLines(store.items(), top).forEach((line) => lines.push(line));
  }
  return lines;
}

function dispatch(tokens, store, hist) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === 'SET') {
    return cmdSet(store, hist, args);
  }
  if (cmd === 'DEL') {
    return cmdDel(store, hist, args);
  }
  if (cmd === 'CALC') {
    return cmdCalc(store, hist, args);
  }
  if (cmd === 'CONV') {
    return cmdConv(store, hist, args);
  }
  if (cmd === 'HIST') {
    return handleHist(hist, args);
  }
  if (cmd === 'UNDO') {
    if (args.length !== 0) {
      return ['ERR ARG UNDO'];
    }
    const undone = hist.undo(store);
    if (!undone.ok) {
      return ['ERR EMPTY'];
    }
    return ['OK UNDO ' + undone.kind + ' ' + undone.name];
  }
  if (cmd === 'STATS') {
    return handleStats(store, args);
  }
  return ['ERR CMD ' + tokens[0]];
}

function run(text) {
  const store = new Store();
  const hist = new History();
  const out = [];
  const lines = text.split('\n');
  for (const line of lines) {
    const tokens = tokenize(line);
    if (isComment(tokens)) {
      continue;
    }
    const cmd = tokens[0].toUpperCase();
    if (cmd === 'EOF' || cmd === 'QUIT') {
      break;
    }
    dispatch(tokens, store, hist).forEach((line2) => out.push(line2));
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, 'utf8');
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join('\n') + '\n');
  }
}

main();
