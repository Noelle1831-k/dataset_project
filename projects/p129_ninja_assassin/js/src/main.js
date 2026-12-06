"use strict";

const fs = require("fs");
const {
  MAX_ENERGY,
  MAX_STEPS,
  MAX_TILES,
  argCount,
  boundedInt,
  parseCmd,
  validId,
} = require("./parser");
const { createMission } = require("./store");
const { spawn, advance, strike } = require("./mutations");
const {
  createJournal,
  record,
  discard,
  rollback,
  undoLine,
  historyLine,
} = require("./history");
const { dispatchQuery } = require("./query");
const { rankLines, rankSummary } = require("./ranking");
const { stateLine, statsLine } = require("./analytics");

function handleInit(args) {
  if (!argCount(args, 2)) {
    return { mission: null, lines: ["ERR ARGS"] };
  }
  const tiles = boundedInt(args[0], 1, MAX_TILES);
  const energy = boundedInt(args[1], 1, MAX_ENERGY);
  if (tiles === null || energy === null) {
    return { mission: null, lines: ["ERR RANGE"] };
  }
  return {
    mission: createMission(tiles, energy),
    lines: [`OK INIT tiles=${tiles} energy=${energy}`],
  };
}

function dispatch(mission, journal, verb, args) {
  if (verb === "SPAWN") {
    if (!argCount(args, 4)) {
      return ["ERR ARGS"];
    }
    if (!validId(args[0])) {
      return ["ERR ARGS"];
    }
    const pos = boundedInt(args[1], 0, MAX_TILES);
    const pri = boundedInt(args[2], 1, 5);
    const armor = boundedInt(args[3], 0, 100);
    if (pos === null || pri === null || armor === null) {
      return ["ERR RANGE"];
    }
    record(journal, mission, "SPAWN");
    const result = spawn(mission, args[0], pos, pri, armor);
    if (result.err !== null) {
      discard(journal);
      return [result.err];
    }
    return [result.line];
  }
  if (verb === "MOVE" || verb === "SNEAK") {
    if (!argCount(args, 1)) {
      return ["ERR ARGS"];
    }
    const steps = boundedInt(args[0], -MAX_STEPS, MAX_STEPS);
    if (steps === null) {
      return ["ERR RANGE"];
    }
    record(journal, mission, verb);
    const result = advance(mission, steps, verb === "SNEAK");
    if (result.err !== null) {
      discard(journal);
      return [result.err];
    }
    return [result.line];
  }
  if (verb === "STRIKE") {
    if (!argCount(args, 1)) {
      return ["ERR ARGS"];
    }
    if (!validId(args[0])) {
      return ["ERR ARGS"];
    }
    record(journal, mission, "STRIKE");
    const result = strike(mission, args[0]);
    if (result.err !== null) {
      discard(journal);
      return [result.err];
    }
    return [result.line];
  }
  if (verb === "UNDO") {
    if (!argCount(args, 0)) {
      return ["ERR ARGS"];
    }
    const done = rollback(journal, mission);
    if (done === null) {
      return ["ERR NO_UNDO"];
    }
    return [undoLine(mission, done)];
  }
  if (verb === "QUERY") {
    if (!argCount(args, 1)) {
      return ["ERR ARGS"];
    }
    const body = dispatchQuery(mission, args[0].toLowerCase());
    if (body === null) {
      return ["ERR BAD_QUERY"];
    }
    return [`OK QUERY ${args[0].toLowerCase()} ${body[0]}`].concat(body.slice(1));
  }
  if (verb === "RANK") {
    if (!argCount(args, 1)) {
      return ["ERR ARGS"];
    }
    const limit = boundedInt(args[0], 1, 1000);
    if (limit === null) {
      return ["ERR RANGE"];
    }
    const body = rankLines(mission, limit);
    return [`OK RANK ${body[0]}`].concat(body.slice(1));
  }
  if (verb === "STATS") {
    if (!argCount(args, 0)) {
      return ["ERR ARGS"];
    }
    return [statsLine(mission)];
  }
  if (verb === "STATE") {
    if (!argCount(args, 0)) {
      return ["ERR ARGS"];
    }
    return [stateLine(mission)];
  }
  if (verb === "HISTORY") {
    if (!argCount(args, 0)) {
      return ["ERR ARGS"];
    }
    return [historyLine(journal)];
  }
  if (verb === "BEST") {
    if (!argCount(args, 0)) {
      return ["ERR ARGS"];
    }
    return [rankSummary(mission)];
  }
  return ["ERR UNKNOWN"];
}

function run(text) {
  const out = [];
  const lines = text.split("\n");
  let mission = null;
  let journal = createJournal();
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parseCmd(lines[i]);
    if (parsed === null) {
      continue;
    }
    const verb = parsed.verb;
    const args = parsed.args;
    if (verb === "QUIT") {
      out.push("BYE");
      break;
    }
    if (verb === "INIT") {
      const result = handleInit(args);
      for (let k = 0; k < result.lines.length; k += 1) {
        out.push(result.lines[k]);
      }
      if (result.mission !== null) {
        mission = result.mission;
        journal = createJournal();
      }
      continue;
    }
    if (mission === null) {
      out.push("ERR NO_INIT");
      continue;
    }
    const produced = dispatch(mission, journal, verb, args);
    for (let k = 0; k < produced.length; k += 1) {
      out.push(produced[k]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(`${out.join("\n")}\n`);
  }
  return 0;
}

process.exitCode = main();
