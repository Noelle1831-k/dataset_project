"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createEngine } = require("./ops");

const EXIT_VERBS = ["EXIT", "QUIT"];
const STOP = { stop: true, lines: [] };

function route(engine, line) {
  // Translate one raw line into { stop, lines }.
  const tokens = lexer.tokenize(line);
  const { verb, args } = lexer.splitVerb(tokens);
  if (verb === null) {
    return { stop: false, lines: [] };
  }
  if (EXIT_VERBS.indexOf(verb) >= 0) {
    return STOP;
  }
  const decoded = lexer.parsePairs(args);
  if (decoded.error !== null) {
    return { stop: false, lines: ["ERR SYNTAX"] };
  }
  const result = engine.apply(verb, decoded.pairs);
  return { stop: false, lines: result.lines };
}

function run(text, write) {
  // Read the protocol stream until EOF or an explicit quit verb.
  const engine = createEngine();
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const raw = lines[index].trim();
    index += 1;
    if (raw === "") {
      continue;
    }
    const out = route(engine, raw);
    if (out.stop) {
      break;
    }
    out.lines.forEach((entry) => {
      write(entry + "\n");
    });
  }
  return 0;
}

function main() {
  // Process entry point: whole-stdin slurp, deterministic line loop.
  const text = fs.readFileSync(0, "utf8");
  return run(text, (chunk) => process.stdout.write(chunk));
}

process.exitCode = main();
