"use strict";

const fs = require("fs");
const { tokenize, allowedKeys, decodeUint } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { validType } = require("./domain");
const { renderState, renderStats, renderFilter, renderRank } = require("./metrics");

function createRouter() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);

  function report(tokens) {
    const mode = tokens.mode || "";
    if (mode === "state" && allowedKeys(tokens, new Set(["mode"]))) {
      return [renderState(registry)];
    }
    if (mode === "stats" && allowedKeys(tokens, new Set(["mode"]))) {
      return [renderStats(registry)];
    }
    if (mode === "rank" && allowedKeys(tokens, new Set(["mode", "top"]))) {
      if (!registry.state.active) return ["ERR STATE"];
      return renderRank(registry, decodeUint(tokens, "top", 1, 10, 3));
    }
    if (mode === "filter" && allowedKeys(tokens, new Set(["mode", "type", "min_level"]))) {
      if (!registry.state.active) return ["ERR STATE"];
      const kind = tokens.type;
      if (kind !== undefined && !validType(kind)) return ["ERR ARG"];
      return renderFilter(registry, kind, decodeUint(tokens, "min_level", 1, 3, 1));
    }
    return ["ERR ARG"];
  }

  function dispatch(command, tokens) {
    if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
    if (command === "INIT") return { lines: [ops.init(tokens)], stop: false };
    if (command === "BUILD") {
      if (!allowedKeys(tokens, new Set(["id", "type"]))) return { lines: ["ERR ARG"], stop: false };
      return { lines: [ops.build(tokens)], stop: false };
    }
    if (command === "RECRUIT") {
      if (!allowedKeys(tokens, new Set(["n"]))) return { lines: ["ERR ARG"], stop: false };
      return { lines: [ops.recruit(tokens)], stop: false };
    }
    if (command === "RAID") {
      if (!allowedKeys(tokens, new Set(["target", "units"]))) return { lines: ["ERR ARG"], stop: false };
      return { lines: [ops.raid(tokens)], stop: false };
    }
    if (command === "STEP") {
      if (!allowedKeys(tokens, new Set(["turns"]))) return { lines: ["ERR ARG"], stop: false };
      return { lines: [ops.step(tokens)], stop: false };
    }
    if (command === "ROLLBACK") {
      if (!allowedKeys(tokens, new Set(["n"]))) return { lines: ["ERR ARG"], stop: false };
      return { lines: [ops.rollback(tokens)], stop: false };
    }
    if (command === "REPORT") return { lines: report(tokens), stop: false };
    return { lines: ["ERR UNKNOWN"], stop: false };
  }

  return { dispatch };
}

function run(text) {
  const router = createRouter();
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const parsed = tokenize(raw);
    if (parsed.error === null && parsed.command === "") continue;
    if (parsed.error !== null) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    let result;
    try {
      result = router.dispatch(parsed.command, parsed.tokens);
    } catch (error) {
      result = { lines: ["ERR ARG"], stop: false };
    }
    output.push(...result.lines);
    if (result.stop) break;
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length) process.stdout.write(lines.join("\n") + "\n");
}

main();
