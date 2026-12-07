const fs = require("fs");
const { LexError, parsePairs, splitTokens } = require("./lexer");
const { createEngine } = require("./ops");

function run(text, write) {
  const engine = createEngine();
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line === "") continue;
    let lines;
    try {
      const parsed = splitTokens(line);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
      lines = engine.execute(parsed.command, parsePairs(parsed.tokens));
    } catch (error) {
      lines = ["ERR " + (error instanceof LexError ? error.code : "SYNTAX")];
    }
    write(lines.join("\n") + "\n");
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"), (text) => process.stdout.write(text));
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { run, main };
