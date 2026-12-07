"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const pc = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const st = require("./store");

class Engine {
  constructor() {
    this.store = new st.Store();
    this.journal = new historyModule.History();
  }

  dispatch(tokens) {
    const command = tokens[0];
    if (command === "ADD") {
      return this.doAdd(tokens);
    }
    if (command === "UPDATE") {
      return this.doUpdate(tokens);
    }
    if (command === "DEL") {
      return this.doDelete(tokens);
    }
    if (command === "PURGE") {
      return this.doPurge(tokens);
    }
    if (command === "UNDO") {
      if (tokens.length !== 1) {
        return ["ERR ARGS"];
      }
      return [historyModule.replay(this.store, this.journal)];
    }
    if (command === "QUERY") {
      return this.doQuery(tokens);
    }
    if (command === "TOP") {
      return this.doTop(tokens);
    }
    if (command === "STATS") {
      if (tokens.length !== 1) {
        return ["ERR ARGS"];
      }
      return [analytics.formatStats(analytics.computeStats(this.store))];
    }
    return ["ERR UNKNOWN_CMD"];
  }

  doAdd(tokens) {
    if (tokens.length !== 6) {
      return ["ERR ARGS"];
    }
    const id = pc.parseId(tokens[1]);
    if (id === null) {
      return ["ERR BAD_ID"];
    }
    if (!pc.validWord(tokens[2], pc.MAX_NAME)) {
      return ["ERR BAD_NAME"];
    }
    const size = pc.parseUint(tokens[3], pc.MAX_BYTES);
    if (size === null) {
      return ["ERR BAD_SIZE"];
    }
    if (pc.parseOwner(tokens[4]) === null) {
      return ["ERR BAD_OWNER"];
    }
    const depth = pc.parseUint(tokens[5], pc.MAX_DEPTH);
    if (depth === null) {
      return ["ERR BAD_DEPTH"];
    }
    return [mutations.applyAdd(this.store, this.journal, id, tokens[2], size, tokens[4], depth)];
  }

  doUpdate(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const id = pc.parseId(tokens[1]);
    if (id === null) {
      return ["ERR BAD_ID"];
    }
    const size = pc.parseUint(tokens[2], pc.MAX_BYTES);
    if (size === null) {
      return ["ERR BAD_SIZE"];
    }
    return [mutations.applyUpdate(this.store, this.journal, id, size)];
  }

  doDelete(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const id = pc.parseId(tokens[1]);
    if (id === null) {
      return ["ERR BAD_ID"];
    }
    return [mutations.applyDelete(this.store, this.journal, id)];
  }

  doPurge(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const owner = pc.parseOwner(tokens[1]);
    if (owner === null) {
      return ["ERR BAD_OWNER"];
    }
    return [mutations.applyPurge(this.store, this.journal, owner)];
  }

  doQuery(tokens) {
    if (tokens.length !== 4) {
      return ["ERR ARGS"];
    }
    const bounds = pc.parseBounds(tokens[1], tokens[2]);
    if (bounds === null) {
      return ["ERR BAD_RANGE"];
    }
    const owner = tokens[3];
    if (owner !== "*" && pc.parseOwner(owner) === null) {
      return ["ERR BAD_OWNER"];
    }
    const rows = query.queryRange(this.store, bounds.low, bounds.high, owner);
    const lines = [`OK QUERY ${rows.length}`];
    const rendered = query.renderRows(rows);
    for (let i = 0; i < rendered.length; i += 1) {
      lines.push(rendered[i]);
    }
    return lines;
  }

  doTop(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const k = pc.parseUint(tokens[1], pc.MAX_ID);
    if (k === null || k < 1) {
      return ["ERR BAD_K"];
    }
    const rows = ranking.topK(this.store, k);
    const lines = [`OK TOP ${rows.length}`];
    const rendered = ranking.renderRanked(rows);
    for (let i = 0; i < rendered.length; i += 1) {
      lines.push(rendered[i]);
    }
    return lines;
  }
}

function run() {
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (error) {
    input = "";
  }
  const engine = new Engine();
  const raw = input.split("\n");
  const output = [];
  for (let i = 0; i < raw.length; i += 1) {
    const tokens = pc.tokenize(raw[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = engine.dispatch(tokens);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exit(run());
