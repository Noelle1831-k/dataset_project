// CommonJS stdin-to-stdout loop for the SocialSkills engine.
const fs = require("fs");
const { tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function run(text, output) {
  const engine = createEngine();
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0) continue;
    const parts = tokenize(line);
    let result;
    try {
      result = engine.execute(parts);
    } catch (error) {
      result = { ok: false, lines: ["ERR DOMAIN"], stop: false };
    }
    for (const message of result.lines) output.write(message + "\n");
    if (result.stop) break;
  }
  output.write("");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input, process.stdout);
  return 0;
}

if (require.main === module) {
  try {
    main();
  } catch (error) {
    process.stdout.write("ERR DOMAIN\n");
  }
}

module.exports = { run, main };
