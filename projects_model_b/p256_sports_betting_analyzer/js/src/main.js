"use strict";
const fs = require("fs");
const { TokenError, tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function dispatcher(engine) {
  return {
    REGISTER: engine.register, UPDATE: engine.update, REMOVE: engine.remove,
    EVAL: engine.evaluate, QUERY: engine.query, ROLLBACK: engine.rollback,
  };
}

function run(text) {
  const engine = createEngine();
  const handlers = dispatcher(engine);
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) continue;
    try {
      const parsed = tokenize(line);
      if (parsed === null) continue;
      const { command, tokens } = parsed;
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(tokens).length > 0) throw new TokenError("BAD_ARG");
        console.log("OK EXIT");
        break;
      }
      if (!Object.prototype.hasOwnProperty.call(handlers, command)) {
        throw new TokenError("SYNTAX");
      }
      for (const output of handlers[command](tokens)) console.log(output);
    } catch (error) {
      if (error instanceof TokenError) console.log("ERR " + error.code);
      else console.log("ERR BAD_ARG");
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) process.exit(main());
module.exports = { run, dispatcher, main };
