"use strict";

const fs = require("fs");
const { MAX_BORDER, MAX_COLOR, MAX_SIDE, EngineError } = require("./domain");
const { tokenize, decodeCommand, decodeId, decodeUint, decodeField, requireArity } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { parseFilter, selectPlacements } = require("./search");
const { calculate, renderCreate, renderPlace, renderAdjust, renderItem, renderReport } = require("./metrics");

function dispatch(tokens, engine) {
  const command = decodeCommand(tokens[0]);
  if (command === "CREATE") {
    requireArity(tokens, 5);
    const canvasId = decodeId(tokens[1]);
    const width = decodeUint(tokens[2], "width", MAX_SIDE);
    const height = decodeUint(tokens[3], "height", MAX_SIDE);
    const background = decodeUint(tokens[4], "bg", MAX_COLOR);
    return [renderCreate(engine.create(canvasId, width, height, background))];
  }
  if (command === "PLACE") {
    requireArity(tokens, 7);
    const canvasId = decodeId(tokens[1]);
    const imageId = decodeId(tokens[2]);
    const x = decodeUint(tokens[3], "x", MAX_SIDE);
    const y = decodeUint(tokens[4], "y", MAX_SIDE);
    const w = decodeUint(tokens[5], "w", MAX_SIDE);
    const h = decodeUint(tokens[6], "h", MAX_SIDE);
    const placement = engine.place(canvasId, imageId, x, y, w, h);
    return [renderPlace(canvasId, placement)];
  }
  if (command === "ADJUST") {
    requireArity(tokens, 5);
    const canvasId = decodeId(tokens[1]);
    const imageId = decodeId(tokens[2]);
    const field = decodeField(tokens[3]);
    let maximum = MAX_SIDE;
    if (field === "rotation") {
      maximum = 270;
    } else if (field === "border") {
      maximum = MAX_BORDER;
    }
    const value = decodeUint(tokens[4], field, maximum);
    engine.adjust(canvasId, imageId, field, value);
    return [renderAdjust(canvasId, imageId, field, value)];
  }
  if (command === "REMOVE") {
    requireArity(tokens, 3);
    const canvasId = decodeId(tokens[1]);
    const imageId = decodeId(tokens[2]);
    engine.remove(canvasId, imageId);
    return ["OK REMOVE " + canvasId + " " + imageId];
  }
  if (command === "ROLLBACK") {
    requireArity(tokens, 3);
    const canvasId = decodeId(tokens[1]);
    const steps = decodeUint(tokens[2], "steps", 1000000);
    const count = engine.rollback(canvasId, steps);
    return ["OK ROLLBACK " + canvasId + " steps=" + steps + " images=" + count];
  }
  if (command === "FILTER") {
    if (tokens.length < 2) {
      throw new EngineError("SYNTAX");
    }
    const canvasId = decodeId(tokens[1]);
    const canvas = engine.repository.resolveCanvas(canvasId);
    const spec = parseFilter(tokens.slice(2));
    const chosen = selectPlacements(canvas, spec);
    return ["COUNT " + chosen.length].concat(chosen.map((item) => renderItem(item)));
  }
  if (command === "REPORT") {
    requireArity(tokens, 2);
    const canvasId = decodeId(tokens[1]);
    const canvas = engine.repository.resolveCanvas(canvasId);
    return [renderReport(canvasId, calculate(canvas), canvas.background)];
  }
  throw new EngineError("SYNTAX");
}

function runStream(text) {
  const engine = createOperationEngine();
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        return { ok: true, lines: output, stop: true };
      }
      output.push("ERR SYNTAX");
      continue;
    }
    try {
      const lines = dispatch(tokens, engine);
      for (const line of lines) {
        output.push(line);
      }
    } catch (error) {
      if (error instanceof EngineError) {
        output.push("ERR " + error.code);
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  return { ok: true, lines: output, stop: false };
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const result = runStream(text);
  if (result.lines.length > 0) {
    process.stdout.write(result.lines.join("\n") + "\n");
  }
}

module.exports = { dispatch, runStream, main };

if (require.main === module) {
  main();
}
