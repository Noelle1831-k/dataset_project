"use strict";

const fs = require("fs");
const { ParseError, splitLine } = require("./parser");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(tokens, environments) {
  const verb = tokens[0];
  if (verb === "ENV") {
    if (tokens.length < 2) {
      throw new ParseError("SYNTAX");
    }
    if (tokens[1] === "CREATE") {
      return mutations.handleEnvCreate(tokens.slice(2), environments);
    }
    if (tokens[1] === "DELETE") {
      return mutations.handleEnvDelete(tokens.slice(2), environments);
    }
    if (tokens[1] === "SHOW") {
      return mutations.handleEnvShow(tokens.slice(2), environments);
    }
    throw new ParseError("UNKNOWN");
  }
  if (verb === "BODY") {
    if (tokens.length < 2) {
      throw new ParseError("SYNTAX");
    }
    return mutations.handleBody(tokens.slice(2), environments, tokens[1]);
  }
  if (verb === "STEP") {
    return mutations.handleStep(tokens.slice(1), environments);
  }
  if (verb === "QUERY") {
    if (tokens.length < 2) {
      throw new ParseError("SYNTAX");
    }
    return query.handleQuery(tokens.slice(2), environments, tokens[1]);
  }
  if (verb === "RANK") {
    return ranking.handleRank(tokens.slice(1), environments);
  }
  if (verb === "STATS") {
    return analytics.handleStats(tokens.slice(1), environments);
  }
  if (verb === "UNDO") {
    return history.handleUndo(tokens.slice(1), environments);
  }
  throw new ParseError("UNKNOWN");
}

function emit(result) {
  if (Array.isArray(result)) {
    for (const line of result) {
      console.log(line);
    }
  } else {
    console.log(result);
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const environments = new Map();
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      emit(dispatch(tokens, environments));
    } catch (error) {
      if (error instanceof ParseError) {
        console.log("ERR " + error.code);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
}

main();
