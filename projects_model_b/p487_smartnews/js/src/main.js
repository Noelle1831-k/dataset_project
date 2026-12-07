"use strict";

const fs = require("fs");
const { parseLine, ensureKeys } = require("./lexer");
const { createEngine } = require("./ops");

const ROUTES = {
  REGISTER: "register",
  UPDATE: "update",
  REMOVE: "remove",
  PREF: "pref",
  RECOMMEND: "recommend",
  FILTER: "filter",
  INSPECT: "inspect",
  REPORT: "report",
  ROLLBACK: "rollback",
};
const STOPS = new Set(["EXIT", "QUIT", "EOF"]);

function run(text) {
  const engine = createEngine();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (!parsed.ok) {
        output.push(`ERR ${parsed.error}`);
        continue;
      }
      if (parsed.command === null) continue;
      if (STOPS.has(parsed.command)) {
        const keyError = ensureKeys(parsed.fields, [], []);
        if (keyError) {
          output.push(`ERR ${keyError}`);
          continue;
        }
        break;
      }
      const method = ROUTES[parsed.command];
      if (method === undefined) {
        output.push("ERR SYNTAX");
        continue;
      }
      const result = engine[method](parsed.fields);
      if (!result.ok) output.push(`ERR ${result.error}`);
      else for (const line of result.lines) output.push(line);
    } catch (error) {
      output.push("ERR ARG");
    }
  }
  return output.join("\n") + (output.length > 0 ? "\n" : "");
}
const input = fs.readFileSync(0, "utf8");
process.stdout.write(run(input));
