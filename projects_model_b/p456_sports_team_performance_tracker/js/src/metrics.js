"use strict";

const { fail, requireArgs, validateTeam } = require("./lexer");
const { metricValue } = require("./domain");

function averagePossession(team) {
  return team.matches === 0 ? 0 : Math.floor(team.possessionSum / team.matches);
}

function shotAccuracyBp(team) {
  return team.shots === 0 ? 0 : Math.floor(team.goals * 10000 / team.shots);
}

function reportLine(team) {
  return `REPORT team=${team.name} league=${team.league} matches=${team.matches} ` +
    `wins=${team.wins} draws=${team.draws} losses=${team.losses} goals=${team.goals} ` +
    `assists=${team.assists} shots=${team.shots} points=${team.points} ` +
    `poss_avg=${averagePossession(team)} acc_bp=${shotAccuracyBp(team)} last=${team.last}`;
}

function compareTuple(left, right, leftName, rightName) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] > right[index]) return leftName;
    if (left[index] < right[index]) return rightName;
  }
  return "TIE";
}

function report(registry, args) {
  const allowed = ["team", "vs"];
  requireArgs(args, ["team"]);
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) fail("ARG", key);
  }
  const name = validateTeam(args.team);
  const team = registry.get(name);
  if (team === undefined) fail("NOT_FOUND", "team=" + name);
  const lines = [reportLine(team)];
  if (!Object.prototype.hasOwnProperty.call(args, "vs")) return lines;
  const otherName = validateTeam(args.vs);
  const other = registry.get(otherName);
  if (other === undefined) fail("NOT_FOUND", "team=" + otherName);
  const left = [team.points, team.goals, averagePossession(team), shotAccuracyBp(team)];
  const right = [other.points, other.goals, averagePossession(other), shotAccuracyBp(other)];
  const leader = compareTuple(left, right, team.name, other.name);
  lines.push(`COMPARE team=${team.name} vs=${other.name} points=${team.points}:${other.points} ` +
    `goals=${team.goals}:${other.goals} poss_avg=${left[2]}:${right[2]} ` +
    `acc_bp=${left[3]}:${right[3]} leader=${leader}`);
  return lines;
}

function metricSummary(registry, metric) {
  let total = 0;
  for (const team of registry.values()) total += metricValue(team, metric);
  return total;
}

module.exports = { averagePossession, shotAccuracyBp, reportLine, report, metricSummary };
