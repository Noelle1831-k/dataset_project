"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function requireLength(tokens, expected) {
  if (tokens.length !== expected) {
    throw new parser.CliError("SYNTAX");
  }
}

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    requireLength(tokens, 3);
    const width = parser.parseInteger(tokens[1]);
    const height = parser.parseInteger(tokens[2]);
    if (width < 1 || width > store.MAX_DIM) {
      throw new parser.CliError("RANGE");
    }
    if (height < 1 || height > store.MAX_DIM) {
      throw new parser.CliError("RANGE");
    }
    store.initState(state, width, height);
    return "OK INIT " + String(width) + " " + String(height);
  }
  if (command === "TILE") {
    if (tokens.length < 2) {
      throw new parser.CliError("SYNTAX");
    }
    const action = tokens[1];
    if (action === "ADD") {
      requireLength(tokens, 7);
      const tileId = tokens[2];
      if (!parser.validId(tileId)) {
        throw new parser.CliError("ID");
      }
      const kind = parser.parseKind(tokens[3]);
      const x = parser.parseInteger(tokens[4]);
      const y = parser.parseInteger(tokens[5]);
      const value = parser.parseInteger(tokens[6]);
      mutations.addTile(state, tileId, kind, x, y, value);
      return "OK ADD " + tileId;
    }
    if (action === "EDIT") {
      requireLength(tokens, 6);
      const tileId = tokens[2];
      if (!parser.validId(tileId)) {
        throw new parser.CliError("ID");
      }
      const x = parser.parseInteger(tokens[3]);
      const y = parser.parseInteger(tokens[4]);
      const value = parser.parseInteger(tokens[5]);
      mutations.editTile(state, tileId, x, y, value);
      return "OK EDIT " + tileId;
    }
    if (action === "DEL") {
      requireLength(tokens, 3);
      const tileId = tokens[2];
      if (!parser.validId(tileId)) {
        throw new parser.CliError("ID");
      }
      mutations.deleteTile(state, tileId);
      return "OK DEL " + tileId;
    }
    throw new parser.CliError("SYNTAX");
  }
  if (command === "LINK") {
    requireLength(tokens, 3);
    const first = tokens[1];
    const second = tokens[2];
    if (!parser.validId(first) || !parser.validId(second)) {
      throw new parser.CliError("ID");
    }
    mutations.linkTiles(state, first, second);
    return "OK LINK " + first + " " + second;
  }
  if (command === "UNDO") {
    requireLength(tokens, 1);
    history.undo(state);
    return "OK UNDO";
  }
  if (command === "SCORE") {
    requireLength(tokens, 1);
    return analytics.scoreReport(state);
  }
  if (command === "TOP") {
    if (tokens.length !== 3 && tokens.length !== 4) {
      throw new parser.CliError("SYNTAX");
    }
    const k = parser.parseInteger(tokens[1]);
    let kind = 0;
    if (tokens.length === 4) {
      kind = parser.parseKind(tokens[3]);
    }
    return ranking.formatTop(state, k, kind);
  }
  if (command === "STATS") {
    requireLength(tokens, 1);
    return analytics.statsReport(state);
  }
  if (command === "QUIT") {
    requireLength(tokens, 1);
    return "__QUIT__";
  }
  throw new parser.CliError("UNKNOWN");
}

function run(text) {
  const state = store.newState();
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = parser.splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const output = dispatch(state, tokens);
      if (output === "__QUIT__") {
        break;
      }
      if (output !== null && output !== undefined) {
        console.log(output);
      }
    } catch (error) {
      if (error instanceof parser.CliError) {
        console.log("ERR " + error.code);
        continue;
      }
      throw error;
    }
  }
  return 0;
}

run(fs.readFileSync(0, "utf8"));
