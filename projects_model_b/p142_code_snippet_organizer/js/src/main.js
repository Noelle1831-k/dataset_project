"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const ops = require("./ops");

const STOP_VERBS = ["EXIT", "QUIT", "EOF"];

function handleLine(engine, line, out) {
  const tokens = lexer.splitTokens(line);
  if (tokens.length === 0) {
    return true;
  }
  const verbFrame = lexer.parseVerb(tokens);
  if (!verbFrame.ok) {
    out.push("ERR " + verbFrame.code);
    return true;
  }
  if (STOP_VERBS.indexOf(verbFrame.verb) >= 0) {
    return false;
  }
  if (ops.VERBS.indexOf(verbFrame.verb) < 0) {
    out.push("ERR UNKNOWN");
    return true;
  }
  const pairFrame = lexer.parsePairs(tokens.slice(1));
  if (!pairFrame.ok) {
    out.push("ERR " + pairFrame.code);
    return true;
  }
  const result = engine.dispatch(verbFrame.verb, pairFrame.fields);
  if (result.ok) {
    for (let index = 0; index < result.lines.length; index += 1) {
      out.push(result.lines[index]);
    }
  } else {
    out.push("ERR " + result.code);
  }
  return true;
}

function run(text, out) {
  const engine = ops.createEngine();
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    if (!handleLine(engine, lines[index], out)) {
      break;
    }
  }
  return out;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const out = [];
  run(text, out);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();

module.exports = { handleLine, run, STOP_VERBS };
