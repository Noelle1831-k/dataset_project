// stdin/stdout command table, result envelopes, and the guarded CLI loop.

const fs = require("fs");
const { ParseError, readCommand, readPairs } = require("./lexer");
const { createEngine } = require("./ops");

const COMMANDS = {
  register: "register",
  update: "update",
  remove: "remove",
  filter: "filter",
  leaderboard: "leaderboard",
  rollback: "rollback",
  inspect: "inspect",
};

function handleCommand(engine, command, pairs) {
  if (command === "exit" || command === "quit") {
    if (Object.keys(pairs).length > 0) throw new ParseError("ARG");
    return { lines: [], stop: true };
  }
  const method = COMMANDS[command];
  if (method === undefined) throw new ParseError("SYNTAX");
  return { lines: engine[method](pairs), stop: false };
}

function run(lines) {
  const engine = createEngine();
  const output = [];
  for (const raw of lines) {
    if (raw.trim() === "") continue;
    try {
      const tokens = raw.trim().split(/\s+/);
      const command = readCommand(tokens);
      if (command === "exit" || command === "quit") {
        if (tokens.length > 1) throw new ParseError("ARG");
        break;
      }
      const pairs = readPairs(tokens);
      const result = handleCommand(engine, command, pairs);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof ParseError) output.push(`ERR ${error.code}`);
      else output.push("ERR ARG");
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text.split(/\r?\n/));
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

process.exitCode = main();
