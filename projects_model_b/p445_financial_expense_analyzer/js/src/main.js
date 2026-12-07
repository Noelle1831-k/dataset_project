"use strict";
// Command table and stdin-to-stdout engine loop.

const fs = require("fs");
const {
  tokenize,
  decodeInt,
  decodePositive,
  decodeId,
  decodeCategory,
} = require("./lexer");
const { createOperationEngine } = require("./ops");
const { createMetrics, renderTop } = require("./metrics");

function arityError(tokens, exact) {
  if (tokens.length < exact) {
    return "ERR SYNTAX";
  }
  if (tokens.length > exact) {
    return "ERR TOO_MANY";
  }
  return null;
}

function mutationResult(engineCall, renderedLines) {
  if (engineCall.error !== null) {
    return { lines: [engineCall.error], stop: false };
  }
  return { lines: renderedLines(engineCall.lines), stop: false };
}

function handleReport(engine, tokens) {
  if (tokens.length < 2) {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  const mode = tokens[1].text;
  const metrics = createMetrics(engine.registry);
  if (mode === "SUMMARY") {
    if (tokens.length > 2) {
      return { lines: ["ERR TOO_MANY"], stop: false };
    }
    return { lines: metrics.summary(), stop: false };
  }
  if (mode === "CATEGORY") {
    if (tokens.length < 3) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    if (tokens.length > 3) {
      return { lines: ["ERR TOO_MANY"], stop: false };
    }
    const category = decodeCategory(tokens[2]);
    if (category.error !== null) {
      return { lines: [category.error], stop: false };
    }
    if (!engine.registry.names().includes(category.value)) {
      return { lines: ["ERR NOT_FOUND"], stop: false };
    }
    return { lines: metrics.category(category.value), stop: false };
  }
  if (mode === "TOP") {
    if (tokens.length < 3) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    if (tokens.length > 3) {
      return { lines: ["ERR TOO_MANY"], stop: false };
    }
    const limit = decodePositive(tokens[2], 1000000, "ERR BAD_K");
    if (limit.error !== null) {
      return { lines: [limit.error], stop: false };
    }
    if (limit.value === 0) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    return { lines: renderTop(engine.registry, limit.value), stop: false };
  }
  return { lines: ["ERR BAD_MODE"], stop: false };
}

function handleLine(engine, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0].text;
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length > 1) {
      return { lines: ["ERR TOO_MANY"], stop: false };
    }
    return { lines: ["BYE"], stop: true };
  }
  let guard = arityError(tokens, 3);
  if (command === "BUDGET") {
    if (guard !== null) {
      return { lines: [guard], stop: false };
    }
    const category = decodeCategory(tokens[1]);
    if (category.error !== null) {
      return { lines: [category.error], stop: false };
    }
    const limit = decodePositive(tokens[2], 1000000000, "ERR BAD_LIMIT");
    if (limit.error !== null) {
      return { lines: [limit.error], stop: false };
    }
    return mutationResult(engine.setBudget(category.value, limit.value), (lines) => lines);
  }
  if (command === "REGISTER") {
    guard = arityError(tokens, 5);
    if (guard !== null) {
      return { lines: [guard], stop: false };
    }
    const ident = decodeId(tokens[1]);
    if (ident.error !== null) {
      return { lines: [ident.error], stop: false };
    }
    const category = decodeCategory(tokens[2]);
    if (category.error !== null) {
      return { lines: [category.error], stop: false };
    }
    const amount = decodePositive(tokens[3], 1000000000, "ERR BAD_AMOUNT");
    if (amount.error !== null) {
      return { lines: [amount.error], stop: false };
    }
    const day = decodeInt(tokens[4], 1, 366, "ERR BAD_DAY");
    if (day.error !== null) {
      return { lines: [day.error], stop: false };
    }
    return mutationResult(
      engine.register(ident.value, category.value, amount.value, day.value),
      (lines) => lines,
    );
  }
  if (command === "UPDATE") {
    guard = arityError(tokens, 4);
    if (guard !== null) {
      return { lines: [guard], stop: false };
    }
    const ident = decodeId(tokens[1]);
    if (ident.error !== null) {
      return { lines: [ident.error], stop: false };
    }
    const amount = decodePositive(tokens[2], 1000000000, "ERR BAD_AMOUNT");
    if (amount.error !== null) {
      return { lines: [amount.error], stop: false };
    }
    const day = decodeInt(tokens[3], 1, 366, "ERR BAD_DAY");
    if (day.error !== null) {
      return { lines: [day.error], stop: false };
    }
    return mutationResult(engine.update(ident.value, amount.value, day.value), (lines) => lines);
  }
  if (command === "REMOVE") {
    guard = arityError(tokens, 2);
    if (guard !== null) {
      return { lines: [guard], stop: false };
    }
    const ident = decodeId(tokens[1]);
    if (ident.error !== null) {
      return { lines: [ident.error], stop: false };
    }
    return mutationResult(engine.remove(ident.value), (lines) => lines);
  }
  if (command === "ROLLBACK") {
    guard = arityError(tokens, 2);
    if (guard !== null) {
      return { lines: [guard], stop: false };
    }
    const steps = decodePositive(tokens[1], engine.journal.size(), "ERR BAD_STEPS");
    if (steps.error !== null) {
      return { lines: [steps.error], stop: false };
    }
    return mutationResult(engine.rollback(steps.value), (lines) => lines);
  }
  if (command === "REPORT") {
    return handleReport(engine, tokens);
  }
  return { lines: ["ERR UNKNOWN_COMMAND"], stop: false };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createOperationEngine();
  let stopped = false;
  const physicalLines = input.split(/\r?\n/);
  for (const physical of physicalLines) {
    if (stopped) {
      break;
    }
    let result;
    try {
      result = handleLine(engine, physical);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    for (const output of result.lines) {
      console.log(output);
    }
    stopped = result.stop;
  }
}

main();
