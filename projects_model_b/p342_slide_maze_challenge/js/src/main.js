"use strict";

const fs = require("fs");
const { InputError, tokenize } = require("./lexer");
const { DomainError } = require("./domain");
const { createEngine } = require("./ops");

function runStream(text) {
  // Consume the whole transcript, echoing one response per accepted line.
  const engine = createEngine();
  const output = [];
  let stop = false;
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = tokenize(lines[index]);
      if (parsed === null) {
        continue;
      }
      const result = engine.execute(parsed.command, parsed.options);
      result.lines.forEach((line) => output.push(line));
      stop = result.stop;
    } catch (error) {
      if (error instanceof InputError) {
        output.push(`ERR ${error.code}`);
      } else if (error instanceof DomainError) {
        output.push("ERR DOMAIN");
      } else {
        output.push("ERR INTERNAL");
      }
    }
    if (stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runStream(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runStream };
