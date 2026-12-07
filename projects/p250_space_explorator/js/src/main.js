"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function emitRows(rows) {
  for (const row of rows) {
    console.log(row);
  }
}

function dispatch(state, tokens) {
  const head = tokens[0];
  let error = null;
  if (head === "ADD") {
    error = mutations.commandAdd(state, tokens);
  } else if (head === "UPDATE") {
    error = mutations.commandUpdate(state, tokens);
  } else if (head === "DELETE") {
    error = mutations.commandDelete(state, tokens);
  } else if (head === "UNDO") {
    if (tokens.length !== 1) {
      error = "ARG_COUNT";
    } else if (history.stackDepth(state) === 0) {
      error = "NO_HISTORY";
    } else {
      const kind = history.undo(state);
      if (kind === null) {
        error = "NO_HISTORY";
      } else {
        console.log("OK UNDO " + kind);
      }
    }
  } else if (head === "LIST") {
    if (tokens.length !== 2 && tokens.length !== 3) {
      error = "ARG_COUNT";
    } else {
      const bodyType = tokens[1];
      if (bodyType !== "ALL" && !parser.isValidType(bodyType)) {
        error = "TYPE";
      } else {
        let maxDist = null;
        if (tokens.length === 3) {
          maxDist = parser.parseRange(tokens[2], 0, 100000);
          if (maxDist === null) {
            error = "VALUE";
          }
        }
        if (error === null) {
          emitRows(query.listRows(state, bodyType, maxDist));
        }
      }
    }
  } else if (head === "TOP") {
    if (tokens.length !== 3) {
      error = "ARG_COUNT";
    } else if (!ranking.METRIC_FIELDS.includes(tokens[1])) {
      error = "FIELD";
    } else {
      const limit = parser.parseRange(tokens[2], 1, 100);
      if (limit === null) {
        error = "VALUE";
      } else {
        emitRows(ranking.topRows(state, tokens[1], limit));
      }
    }
  } else if (head === "ROUTE") {
    if (tokens.length !== 3) {
      error = "ARG_COUNT";
    } else if (!parser.isValidId(tokens[1])) {
      error = "ID";
    } else if (store.find(state, tokens[1]) === undefined) {
      error = "NOT_FOUND";
    } else {
      const budget = parser.parseRange(tokens[2], 0, 1000000);
      if (budget === null) {
        error = "VALUE";
      } else {
        emitRows(ranking.routeRows(state, tokens[1], budget));
      }
    }
  } else if (head === "STATS") {
    if (tokens.length !== 1) {
      error = "ARG_COUNT";
    } else {
      emitRows(analytics.statsRows(state));
    }
  } else {
    error = "UNKNOWN_CMD";
  }
  if (error !== null) {
    console.log("ERR " + error);
  }
}

function run(text) {
  const state = store.createStore();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.splitTokens(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    dispatch(state, tokens);
  }
  return 0;
}

run(fs.readFileSync(0, "utf8"));
