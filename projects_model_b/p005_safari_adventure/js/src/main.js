"use strict";

const fs = require("fs");
const { InputError, parseLine } = require("./lexer");
const { DomainRuleError } = require("./domain");
const { createEngine } = require("./ops");

const COMMAND_NAMES = ["INIT", "REGISTER", "ACT", "QUERY", "ROLLBACK", "REPORT", "EXIT", "QUIT"];

function dispatch(engine, parsed) {
  const command = parsed.command;
  if (!COMMAND_NAMES.includes(command)) throw new InputError("UNKNOWN_COMMAND");
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(parsed.args).length > 0 || parsed.positionals.length > 0) {
      throw new InputError("BAD_ARG");
    }
    return { lines: ["BYE"], stop: true };
  }
  if (command === "ACT") {
    return { lines: engine.act(parsed.args, parsed.positionals), stop: false };
  }
  if (parsed.positionals.length > 0) throw new InputError("BAD_ARG");
  if (command === "INIT") return { lines: engine.init(parsed.args), stop: false };
  if (command === "REGISTER") return { lines: engine.register(parsed.args), stop: false };
  if (command === "QUERY") return { lines: engine.query(parsed.args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(parsed.args), stop: false };
  return { lines: engine.report(parsed.args), stop: false };
}

function runText(source) {
  const engine = createEngine();
  const output = [];
  const rows = source.split(/\r\n|\n|\r/);
  for (const raw of rows) {
    let parsed;
    try {
      parsed = parseLine(raw);
    } catch (error) {
      if (error instanceof InputError) {
        output.push(`ERR ${error.code}`);
        continue;
      }
      throw error;
    }
    if (parsed === null) continue;
    try {
      const result = dispatch(engine, parsed);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof InputError || error instanceof DomainRuleError) {
        output.push(`ERR ${error.code}`);
        continue;
      }
      throw error;
    }
  }
  return output.join("\n");
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  const rendered = runText(source);
  if (rendered) process.stdout.write(`${rendered}\n`);
}

if (require.main === module) main();

module.exports = { runText, dispatch };
