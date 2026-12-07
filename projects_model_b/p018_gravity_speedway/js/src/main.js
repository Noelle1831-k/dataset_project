/* Gravity Speedway stdin-to-stdout command router. */
const fs = require("fs");
const { decodeFields, tokenizeLine } = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(engine, command, fields) {
  const handlers = {
    REGISTER: engine.register,
    RUN: engine.run,
    TUNE: engine.tune,
    ROLLBACK: engine.rollback,
    FILTER: engine.filter,
    LEADERBOARD: engine.leaderboard,
  };
  if (!Object.prototype.hasOwnProperty.call(handlers, command)) {
    return ["ERR UNKNOWN_CMD"];
  }
  return handlers[command](fields);
}

function runCli() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0 || line.startsWith("#")) {
      continue;
    }
    const tokens = tokenizeLine(line);
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR BAD_ARG");
        continue;
      }
      break;
    }
    const decoded = decodeFields(tokens.slice(1));
    if (decoded.error !== undefined) {
      output.push(decoded.error);
      continue;
    }
    for (const outputLine of dispatch(engine, command, decoded.fields)) {
      output.push(outputLine);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  runCli();
  process.exitCode = 0;
}

module.exports = { dispatch, runCli };
