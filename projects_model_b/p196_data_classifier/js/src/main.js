"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createSample } = require("./domain");
const { createEngine } = require("./ops");

function decodeCoords(tokens) {
  const x = lexer.decodeCoord(tokens[3]);
  if (x.error !== null) {
    return { point: null, error: x.error };
  }
  const y = lexer.decodeCoord(tokens[4]);
  if (y.error !== null) {
    return { point: null, error: y.error };
  }
  return { point: { x: x.value, y: y.value }, error: null };
}

function parseSample(tokens) {
  if (!lexer.isIdentifier(tokens[1]) || !lexer.isLabel(tokens[2])) {
    return { sample: null, error: "SYNTAX" };
  }
  const decoded = decodeCoords(tokens);
  if (decoded.error !== null) {
    return { sample: null, error: decoded.error };
  }
  return {
    sample: createSample(tokens[1], tokens[2], decoded.point.x, decoded.point.y),
    error: null,
  };
}

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { lines: tokens.length === 1 ? [] : ["ERR ARGS"], stop: true };
  }
  if (command === "REGISTER" || command === "UPDATE" || command === "REMOVE") {
    const wanted = command === "REMOVE" ? 2 : 5;
    if (tokens.length !== wanted) {
      return { lines: ["ERR ARGS"], stop: false };
    }
  }
  if (command === "REGISTER" || command === "UPDATE") {
    const parsed = parseSample(tokens);
    if (parsed.error !== null) {
      return { lines: metrics.formatError(parsed.error), stop: false };
    }
    const result = command === "REGISTER"
      ? engine.register(parsed.sample)
      : engine.update(parsed.sample);
    return { lines: metrics.formatResult(result), stop: false };
  }
  if (command === "REMOVE") {
    if (!lexer.isIdentifier(tokens[1])) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: metrics.formatResult(engine.remove(tokens[1])), stop: false };
  }
  if (command === "TRAIN") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARGS"], stop: false };
    }
    return { lines: metrics.formatResult(engine.train()), stop: false };
  }
  if (command === "PREDICT") {
    if (tokens.length !== 3) {
      return { lines: ["ERR ARGS"], stop: false };
    }
    const x = lexer.decodeCoord(tokens[1]);
    const y = lexer.decodeCoord(tokens[2]);
    const error = x.error || y.error;
    if (error !== null) {
      return { lines: metrics.formatError(error), stop: false };
    }
    return { lines: metrics.formatResult(engine.predict(x.value, y.value)), stop: false };
  }
  if (command === "LEADERBOARD") {
    if (tokens.length < 1 || tokens.length > 3) {
      return { lines: ["ERR ARGS"], stop: false };
    }
    let limit = 5;
    let minimum = 0;
    if (tokens.length >= 2) {
      const parsed = lexer.decodeInt(tokens[1], 1, 10);
      if (parsed.error !== null) {
        return { lines: metrics.formatError(parsed.error), stop: false };
      }
      limit = parsed.value;
    }
    if (tokens.length === 3) {
      const parsed = lexer.decodeInt(tokens[2], 0, 10000);
      if (parsed.error !== null) {
        return { lines: metrics.formatError(parsed.error), stop: false };
      }
      minimum = parsed.value;
    }
    return {
      lines: metrics.formatResult(engine.leaderboard(limit, minimum)),
      stop: false,
    };
  }
  if (command === "ROLLBACK") {
    if (tokens.length > 2) {
      return { lines: ["ERR ARGS"], stop: false };
    }
    let steps = 1;
    if (tokens.length === 2) {
      const parsed = lexer.decodeInt(tokens[1], 1, 20);
      if (parsed.error !== null) {
        return { lines: metrics.formatError(parsed.error), stop: false };
      }
      steps = parsed.value;
    }
    return { lines: metrics.formatResult(engine.rollback(steps)), stop: false };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function main() {
  const engine = createEngine();
  const source = fs.readFileSync(0, "utf8");
  const physical = source.split(/\r?\n/);
  for (const raw of physical) {
    const stripped = raw.trim();
    if (stripped.length === 0) {
      continue;
    }
    let outcome;
    try {
      outcome = dispatch(engine, lexer.tokenize(stripped));
    } catch (error) {
      outcome = { lines: ["ERR INTERNAL"], stop: false };
    }
    for (const line of outcome.lines) {
      console.log(line);
    }
    if (outcome.stop) {
      break;
    }
  }
}

main();
