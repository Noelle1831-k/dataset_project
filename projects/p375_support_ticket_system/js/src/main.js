"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function applyMutation(state, hist, handler, args) {
  const snapshot = state.snapshot();
  const result = handler(state, args);
  if (!result.ok) {
    return { ok: false, lines: [result.text] };
  }
  hist.record(snapshot);
  return { ok: true, lines: [result.text] };
}

function dispatch(state, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "CREATE") {
    return applyMutation(state, hist, mutations.createTicket, args);
  }
  if (cmd === "UPDATE") {
    return applyMutation(state, hist, mutations.updateTicket, args);
  }
  if (cmd === "ASSIGN") {
    return applyMutation(state, hist, mutations.assignTicket, args);
  }
  if (cmd === "ESCALATE") {
    return applyMutation(state, hist, mutations.escalateTicket, args);
  }
  if (cmd === "PURGE") {
    return applyMutation(state, hist, mutations.purgeTickets, args);
  }
  if (cmd === "UNDO") {
    if (args.length > 0) {
      return { ok: false, lines: ["ERR SYNTAX"] };
    }
    const snapshot = hist.undo();
    if (snapshot === null) {
      return { ok: false, lines: ["ERR UNDO_EMPTY"] };
    }
    state.restore(snapshot);
    return { ok: true, lines: ["OK UNDO " + snapshot.length] };
  }
  if (cmd === "QUERY") {
    return query.runQuery(state, args);
  }
  if (cmd === "TOP") {
    return ranking.runTop(state, args);
  }
  if (cmd === "STATS") {
    if (args.length > 0) {
      return { ok: false, lines: ["ERR SYNTAX"] };
    }
    return { ok: true, lines: analytics.buildStats(state) };
  }
  return { ok: false, lines: ["ERR SYNTAX"] };
}

function main() {
  const state = new store.Store(store.MAX_TICKETS);
  const hist = new history.History(history.MAX_HISTORY);
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  for (const raw of input.split(/\r\n|\r|\n/)) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(state, hist, tokens);
    for (const line of result.lines) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
