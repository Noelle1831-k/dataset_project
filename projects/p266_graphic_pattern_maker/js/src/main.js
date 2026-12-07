"use strict";

const fs = require("fs");
const rules = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const { History } = require("./history");
const view = require("./query");
const analytics = require("./analytics");

class Engine {
  constructor() {
    this.canvas = null;
    this.library = new store.PatternLibrary();
    this.history = new History();
  }

  cmdInit(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const width = rules.parseUnsigned(tokens[1]);
    const height = rules.parseUnsigned(tokens[2]);
    if (!width.ok || !height.ok) {
      return ["ERR ARGS"];
    }
    const canvas = store.makeCanvas(width.value, height.value);
    if (canvas === null) {
      return ["ERR INIT"];
    }
    this.canvas = canvas;
    this.history.clear();
    return ["OK"];
  }

  cmdDef(tokens) {
    if (tokens.length !== 5) {
      return ["ERR ARGS"];
    }
    const width = rules.parseUnsigned(tokens[2]);
    const height = rules.parseUnsigned(tokens[3]);
    if (!width.ok || !height.ok) {
      return ["ERR ARGS"];
    }
    const cells = rules.parseCells(tokens[4], width.value * height.value);
    if (cells === null) {
      return ["ERR DEF"];
    }
    const pattern = store.makePattern(tokens[1], width.value, height.value, cells);
    if (pattern === null) {
      return ["ERR DEF"];
    }
    if (!this.library.add(pattern)) {
      return ["ERR DEF"];
    }
    return ["OK"];
  }

  cmdApply(tokens) {
    if (tokens.length !== 7) {
      return ["ERR ARGS"];
    }
    const nums = [];
    for (let i = 2; i < 7; i += 1) {
      const parsed = rules.parseInteger(tokens[i]);
      if (!parsed.ok) {
        return ["ERR ARGS"];
      }
      nums.push(parsed.value);
    }
    const err = mutations.applyPattern(this.canvas, this.library, this.history,
      tokens[1], nums[0], nums[1], nums[2], nums[3], nums[4]);
    if (err !== null) {
      return ["ERR " + err];
    }
    return ["OK"];
  }

  cmdFill(tokens) {
    if (tokens.length !== 6) {
      return ["ERR ARGS"];
    }
    const nums = [];
    for (let i = 1; i < 6; i += 1) {
      const parsed = rules.parseInteger(tokens[i]);
      if (!parsed.ok) {
        return ["ERR ARGS"];
      }
      nums.push(parsed.value);
    }
    const err = mutations.fillRect(this.canvas, this.history,
      nums[0], nums[1], nums[2], nums[3], nums[4]);
    if (err !== null) {
      return ["ERR " + err];
    }
    return ["OK"];
  }

  cmdUndo(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const parsed = rules.parseInteger(tokens[1]);
    if (!parsed.ok) {
      return ["ERR ARGS"];
    }
    const err = this.history.undo(this.canvas, parsed.value);
    if (err !== null) {
      return ["ERR " + err];
    }
    return ["OK"];
  }

  cmdPix(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const px = rules.parseInteger(tokens[1]);
    const py = rules.parseInteger(tokens[2]);
    if (!px.ok || !py.ok) {
      return ["ERR ARGS"];
    }
    if (this.canvas === null) {
      return ["ERR NOINIT"];
    }
    const found = view.pixelValue(this.canvas, px.value, py.value);
    if (!found.found) {
      return ["ERR BOUNDS"];
    }
    return [String(found.value)];
  }

  cmdStats(tokens) {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return analytics.statsLines(this.canvas);
  }

  dispatch(tokens) {
    const name = tokens[0];
    if (name === "INIT") {
      return this.cmdInit(tokens);
    }
    if (name === "DEF") {
      return this.cmdDef(tokens);
    }
    if (name === "APPLY") {
      return this.cmdApply(tokens);
    }
    if (name === "FILL") {
      return this.cmdFill(tokens);
    }
    if (name === "UNDO") {
      return this.cmdUndo(tokens);
    }
    if (name === "PIX") {
      return this.cmdPix(tokens);
    }
    if (name === "STATS") {
      return this.cmdStats(tokens);
    }
    return ["ERR CMD"];
  }
}

function run(source) {
  const engine = new Engine();
  const out = [];
  const lines = source.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = rules.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT" || tokens[0] === "EOF") {
      break;
    }
    const produced = engine.dispatch(tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  const lines = run(source);
  for (let i = 0; i < lines.length; i += 1) {
    console.log(lines[i]);
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { Engine, run, main };
