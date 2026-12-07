const fs = require("fs");
const { DomainError } = require("./domain");
const { tokenize, expect, parseCode, parseBoundedInt, parsePlan, parseQty } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { leaderboard } = require("./search");

function dispatch(tokens, engine) {
  const command = tokens[0];
  if (command === "REGISTER") {
    expect(tokens, 4);
    return engine.register(parseCode(tokens[1]), parsePlan(tokens[2]), parseBoundedInt(tokens[3], 10000, 99999));
  }
  if (command === "CATALOG") {
    expect(tokens, 6);
    return engine.catalog(
      parseCode(tokens[1]),
      parseCode(tokens[2]),
      parseBoundedInt(tokens[3], 100, 10000),
      parseBoundedInt(tokens[4], 5, 120),
      parseBoundedInt(tokens[5], 1, 127)
    );
  }
  if (command === "SELECT") {
    expect(tokens, 4);
    return engine.select(parseCode(tokens[1]), parseCode(tokens[2]), parseQty(tokens[3]));
  }
  if (command === "CANCEL") {
    expect(tokens, 3);
    return engine.cancel(parseCode(tokens[1]), parseCode(tokens[2]));
  }
  if (command === "SCHEDULE") {
    expect(tokens, 4);
    return engine.schedule(parseCode(tokens[1]), parseBoundedInt(tokens[2], 0, 6), parseBoundedInt(tokens[3], 0, 3));
  }
  if (command === "LEADERBOARD") {
    expect(tokens, 2);
    return leaderboard(engine.registry, parseBoundedInt(tokens[1], 1, 5));
  }
  if (command === "ROLLBACK") {
    expect(tokens, 2);
    return engine.rollback(parseCode(tokens[1]));
  }
  throw new DomainError("SYNTAX");
}

function main() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    let tokens;
    try {
      tokens = tokenize(line);
      if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
        break;
      }
      for (const output of dispatch(tokens, engine)) {
        process.stdout.write(output + "\n");
      }
    } catch (error) {
      if (error instanceof DomainError) {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        throw error;
      }
    }
  }
  return 0;
}

main();
