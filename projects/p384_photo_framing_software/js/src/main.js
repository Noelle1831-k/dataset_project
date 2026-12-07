"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const M = require("./mutations");
const H = require("./history");
const Q = require("./query");
const A = require("./analytics");

function dispatch(st, tokens) {
  const name = tokens[0];
  if (name === "CREATE") {
    return [M.cmdCreate(st, tokens).line];
  }
  if (name === "FRAME") {
    return [M.cmdFrame(st, tokens).line];
  }
  if (name === "MOVE") {
    return [M.cmdMove(st, tokens).line];
  }
  if (name === "RESIZE") {
    return [M.cmdResize(st, tokens).line];
  }
  if (name === "EFFECT") {
    return [M.cmdEffect(st, tokens).line];
  }
  if (name === "DELETE") {
    return [M.cmdDelete(st, tokens).line];
  }
  if (name === "UNDO") {
    if (!P.arity(tokens, 1)) {
      return ["ERR ARG"];
    }
    return [H.cmdUndo(st).line];
  }
  if (name === "LIST") {
    return Q.cmdList(st, tokens).lines;
  }
  if (name === "STATS") {
    if (!P.arity(tokens, 1)) {
      return ["ERR ARG"];
    }
    return [A.cmdStats(st).line];
  }
  return ["ERR CMD"];
}

function run(text) {
  const st = new S.Store();
  const lines = text.split(/\r?\n/);
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = P.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (P.arity(tokens, 1)) {
        break;
      }
      out.push("ERR ARG");
      continue;
    }
    const produced = dispatch(st, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
