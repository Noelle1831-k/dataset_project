"use strict";

const { fail, decodeInt, requireArgs, validateTeam, validateLeague } = require("./lexer");
const { createTeam, validResult, applyMatch } = require("./domain");

function exact(args, names) {
  requireArgs(args, names);
  for (const key of Object.keys(args)) {
    if (!names.includes(key)) fail("ARG", key);
  }
}

function intArg(args, key, low, high) {
  const value = decodeInt(args[key]);
  if (value === undefined) fail("ARG", key);
  if (value < low || value > high) fail("RANGE", key);
  return value;
}

function register(registry, journal, args) {
  exact(args, ["team", "league"]);
  const name = validateTeam(args.team);
  const league = validateLeague(args.league);
  if (registry.has(name)) fail("EXISTS", "team=" + name);
  registry.add(createTeam(name, league));
  journal.recordCreate(name);
  return `OK REGISTER team=${name} league=${league}`;
}

function amend(registry, journal, args) {
  exact(args, ["team", "league"]);
  const name = validateTeam(args.team);
  const league = validateLeague(args.league);
  const team = registry.get(name);
  if (team === undefined) fail("NOT_FOUND", "team=" + name);
  const oldLeague = team.league;
  team.league = league;
  journal.recordUpdate(name, oldLeague);
  return `OK AMEND team=${name} league=${league}`;
}

function record(registry, journal, args) {
  exact(args, ["team", "goals", "assists", "shots", "possession", "result"]);
  const name = validateTeam(args.team);
  const team = registry.get(name);
  if (team === undefined) fail("NOT_FOUND", "team=" + name);
  const goals = intArg(args, "goals", 0, 99);
  const assists = intArg(args, "assists", 0, 99);
  const shots = intArg(args, "shots", 0, 99);
  const possession = intArg(args, "possession", 0, 100);
  const result = args.result;
  if (!validResult(result)) fail("ARG", "result");
  if (goals > shots) fail("ARG", "goals>shots");
  const oldLast = applyMatch(team, goals, assists, shots, possession, result);
  journal.recordMatch(name, goals, assists, shots, possession, result, oldLast);
  return `OK RECORD team=${name} goals=${goals} points=${team.points} matches=${team.matches}`;
}

function rollback(registry, journal, args) {
  exact(args, ["steps"]);
  const steps = intArg(args, "steps", 1, 4096);
  if (journal.size() === 0) fail("EMPTY");
  const undone = journal.rollback(registry, steps);
  return `OK ROLLBACK requested=${steps} undone=${undone} journal=${journal.size()}`;
}

module.exports = { register, amend, record, rollback };
