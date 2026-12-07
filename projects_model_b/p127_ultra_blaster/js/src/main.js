/* Command dispatch and the stdin-to-stdout simulation loop. */
"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createEngine } = require("./ops");
const { createQuery } = require("./search");
const { evaluateMetrics, renderHeader, renderRow } = require("./metrics");

function execute(command, args, engine) {
  try {
    if (command === "INIT") {
      return { ok: true, lines: [engine.init(args)], stop: false };
    }
    if (command === "DEPLOY") {
      return { ok: true, lines: [engine.deploy(args)], stop: false };
    }
    if (command === "FIRE") {
      return { ok: true, lines: [engine.fire(args)], stop: false };
    }
    if (command === "BOOST") {
      return { ok: true, lines: [engine.boost(args)], stop: false };
    }
    if (command === "STEP") {
      return { ok: true, lines: [engine.step(args)], stop: false };
    }
    if (command === "UNDO") {
      return { ok: true, lines: [engine.undo(args)], stop: false };
    }
    if (command === "REPORT") {
      if (!engine.isActive()) {
        throw new lexer.LexError("ERR STATE");
      }
      const query = createQuery(args);
      const world = engine.getWorld();
      const enemies = engine.registry.ordered();
      const matching = query.matches(enemies);
      const selected = query.select(enemies);
      const summary = evaluateMetrics(enemies);
      const lines = [renderHeader(world, summary, matching.length, selected.length)];
      for (const enemy of selected) {
        lines.push(renderRow(enemy));
      }
      return { ok: true, lines, stop: false };
    }
    return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
  } catch (error) {
    const code = error instanceof lexer.LexError ? error.code : "ERR SYNTAX";
    return { ok: false, lines: [code], stop: false };
  }
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    let parsed;
    try {
      parsed = lexer.tokenize(raw);
    } catch (error) {
      const code = error instanceof lexer.LexError ? error.code : "ERR SYNTAX";
      process.stdout.write(code + "\n");
      continue;
    }
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      break;
    }
    const result = execute(parsed.command, parsed.args, engine);
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
  }
}

main();
