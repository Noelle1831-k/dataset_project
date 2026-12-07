"use strict";

const fs = require("fs");

const { checkKeys, parseBoundedInt, parseChoice, stripPythonSpace, tokenize, validSlug } = require("./lexer");
const { renderRank, renderStats } = require("./metrics");
const { createEngine } = require("./ops");
const { SORTS, rankPlayers } = require("./search");

function good(lines, stop) {
  return { ok: true, stop: stop === true, lines };
}

function bad(code) {
  return { ok: false, stop: false, lines: ["ERR " + code] };
}

function handle(engine, cmd, args) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(args).length > 0) {
      return bad("ARGS");
    }
    return good([], true);
  }
  if (cmd === "INIT") {
    const keyError = checkKeys(args, [], ["mode", "limit"]);
    if (keyError) {
      return bad(keyError);
    }
    const rawMode = args.mode === undefined ? "team" : args.mode;
    const modeChoice = parseChoice(rawMode, ["duel", "team"]);
    if (modeChoice[1]) {
      return bad(modeChoice[1]);
    }
    const mode = modeChoice[0];
    const rawLimit = args.limit === undefined ? (mode === "duel" ? "2" : "8") : args.limit;
    const limitChoice = parseBoundedInt(rawLimit, 1, 64);
    if (limitChoice[1]) {
      return bad(limitChoice[1]);
    }
    const limit = limitChoice[0];
    if (mode === "duel" && limit !== 2) {
      return bad("RANGE");
    }
    return { stop: false, lines: [engine.init(mode, limit)] };
  }
  if (cmd === "REGISTER") {
    const keyError = checkKeys(args, ["id", "hero", "team", "atk", "def"]);
    if (keyError) {
      return bad(keyError);
    }
    const pid = args.id;
    if (!validSlug(pid)) {
      return bad("BAD_ID");
    }
    const heroChoice = parseChoice(args.hero, ["blade", "guard", "scout"]);
    if (heroChoice[1]) {
      return bad(heroChoice[1]);
    }
    const teamChoice = parseChoice(args.team, ["red", "blue"]);
    if (teamChoice[1]) {
      return bad(teamChoice[1]);
    }
    const attackChoice = parseBoundedInt(args.atk, 1, 20);
    if (attackChoice[1]) {
      return bad(attackChoice[1]);
    }
    const defenseChoice = parseBoundedInt(args.def, 0, 20);
    if (defenseChoice[1]) {
      return bad(defenseChoice[1]);
    }
    return {
      stop: false,
      lines: [engine.register(pid, heroChoice[0], teamChoice[0], attackChoice[0], defenseChoice[0])],
    };
  }
  if (cmd === "STRIKE") {
    const keyError = checkKeys(args, ["attacker", "target", "power"]);
    if (keyError) {
      return bad(keyError);
    }
    const powerChoice = parseBoundedInt(args.power, 0, 20);
    if (powerChoice[1]) {
      return bad(powerChoice[1]);
    }
    return {
      stop: false,
      lines: [engine.strike(args.attacker, args.target, powerChoice[0])],
    };
  }
  if (cmd === "REMOVE") {
    const keyError = checkKeys(args, ["id"]);
    if (keyError) {
      return bad(keyError);
    }
    if (!validSlug(args.id)) {
      return bad("BAD_ID");
    }
    return { stop: false, lines: [engine.remove(args.id)] };
  }
  if (cmd === "ROLLBACK") {
    const keyError = checkKeys(args, ["steps"]);
    if (keyError) {
      return bad(keyError);
    }
    const stepsChoice = parseBoundedInt(args.steps, 1, 20);
    if (stepsChoice[1]) {
      return bad(stepsChoice[1]);
    }
    return { stop: false, lines: [engine.rollback(stepsChoice[0])] };
  }
  if (cmd === "LEADERBOARD") {
    const keyError = checkKeys(args, [], ["team", "status", "sort", "limit"]);
    if (keyError) {
      return bad(keyError);
    }
    const teamChoice = parseChoice(
      args.team === undefined ? "all" : args.team,
      ["all", "red", "blue"],
    );
    if (teamChoice[1]) {
      return bad(teamChoice[1]);
    }
    const statusChoice = parseChoice(
      args.status === undefined ? "all" : args.status,
      ["all", "active", "down"],
    );
    if (statusChoice[1]) {
      return bad(statusChoice[1]);
    }
    const sortChoice = parseChoice(args.sort === undefined ? "score" : args.sort, SORTS);
    if (sortChoice[1]) {
      return bad(sortChoice[1]);
    }
    const limitChoice = parseBoundedInt(args.limit === undefined ? "5" : args.limit, 1, 20);
    if (limitChoice[1]) {
      return bad(limitChoice[1]);
    }
    const rows = rankPlayers(
      engine.registry.players,
      teamChoice[0],
      statusChoice[0],
      sortChoice[0],
      limitChoice[0],
    );
    return { stop: false, lines: renderRank(rows, sortChoice[0]) };
  }
  if (cmd === "STATS") {
    if (Object.keys(args).length > 0) {
      return bad("ARGS");
    }
    return { stop: false, lines: [renderStats(engine)] };
  }
  return bad("UNKNOWN_CMD");
}

function runText(input) {
  const engine = createEngine();
  const output = [];
  const lines = input.split("\n");
  for (const raw of lines) {
    const line = stripPythonSpace(raw);
    if (!line) {
      continue;
    }
    const parsed = tokenize(line);
    if (parsed.error) {
      output.push("ERR " + parsed.error);
      continue;
    }
    let result;
    try {
      result = handle(engine, parsed.cmd, parsed.args);
    } catch (error) {
      result = { stop: false, lines: ["ERR INTERNAL"] };
    }
    for (const text of result.lines) {
      output.push(text);
    }
    if (result.stop) {
      break;
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = runText(input);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { handle, main, runText };
