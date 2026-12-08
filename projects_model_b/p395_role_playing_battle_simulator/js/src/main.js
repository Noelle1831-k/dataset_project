"use strict";

const fs = require("fs");
const { InputError, tokenize, decodeFields, decodeInt, requireAll, optionalFields } = require("./lexer");
const { SIDES, ROLES, SKILLS, validIdentifier } = require("./domain");
const { createEngine } = require("./ops");
const { filterUnits, SORT_FIELDS } = require("./search");
const { renderReport } = require("./metrics");

function handleCommand(engine, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) throw new InputError("ARG");
    return { lines: ["OK BYE"], stop: true };
  }
  if (command === "INIT") {
    optionalFields(fields, ["teama", "teamb"]);
    const teamA = fields.teama === undefined ? "BLUE" : fields.teama;
    const teamB = fields.teamb === undefined ? "RED" : fields.teamb;
    if (!validIdentifier(teamA) || !validIdentifier(teamB)) throw new InputError("ARG");
    return { lines: [engine.init(teamA, teamB)], stop: false };
  }
  if (command === "REGISTER") {
    const values = requireAll(fields, ["id", "side", "role", "hp", "atk", "def", "spd"]);
    const side = values[1].toUpperCase();
    const role = values[2].toLowerCase();
    if (!validIdentifier(values[0])) throw new InputError("ARG");
    if (!SIDES.includes(side) || !Object.prototype.hasOwnProperty.call(ROLES, role)) throw new InputError("ARG");
    const hp = decodeInt(values[3], 1, 9999);
    const atk = decodeInt(values[4], 1, 999);
    const defense = decodeInt(values[5], 0, 999);
    const spd = decodeInt(values[6], 1, 999);
    return { lines: [engine.register(values[0], side, role, hp, atk, defense, spd)], stop: false };
  }
  if (command === "ACT") {
    const values = requireAll(fields, ["actor", "target", "skill"]);
    const skill = values[2].toLowerCase();
    if (!validIdentifier(values[0]) || !validIdentifier(values[1]) || !SKILLS.includes(skill)) throw new InputError("ARG");
    return { lines: [engine.act(values[0], values[1], skill)], stop: false };
  }
  if (command === "UNDO") {
    if (Object.keys(fields).length > 0) throw new InputError("ARG");
    return { lines: [engine.undo()], stop: false };
  }
  if (command === "STATE") {
    if (Object.keys(fields).length > 0) throw new InputError("ARG");
    return { lines: [engine.statusLine()].concat(engine.unitLines()), stop: false };
  }
  if (command === "REPORT") {
    optionalFields(fields, ["side", "role", "sort", "top"]);
    const side = fields.side === undefined || fields.side === "" ? undefined : fields.side.toUpperCase();
    const role = fields.role === undefined || fields.role === "" ? undefined : fields.role.toLowerCase();
    const field = fields.sort === undefined ? "hp" : fields.sort.toLowerCase();
    const top = decodeInt(fields.top === undefined ? "20" : fields.top, 1, 20);
    if (side !== undefined && !SIDES.includes(side)) throw new InputError("ARG");
    if (role !== undefined && !Object.prototype.hasOwnProperty.call(ROLES, role)) throw new InputError("ARG");
    if (!SORT_FIELDS.includes(field)) throw new InputError("ARG");
    return { lines: renderReport(filterUnits(engine.registry.all(), side, role), field, top), stop: false };
  }
  throw new InputError("UNKNOWN");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    try {
      const { command, fields } = decodeFields(tokens);
      const result = handleCommand(engine, command, fields);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      console.log(`ERR ${error instanceof InputError ? error.code : "UNKNOWN"}`);
    }
  }
  return 0;
}

main();
module.exports = { handleCommand, main };
