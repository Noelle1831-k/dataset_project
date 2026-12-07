// stdin-to-stdout loop with factory wiring and guarded per-line recovery.
const fs = require("fs");
const { ParseError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function runStream(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    if (!raw.trim()) continue;
    let result;
    try {
      const parsed = parseLine(raw);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
      result = engine.execute(parsed.command, parsed.pairs);
    } catch (error) {
      const code = error instanceof ParseError ? error.code : "ARG";
      result = { ok: false, lines: [`ERR ${code}`], stop: false };
    }
    output.push(...result.lines);
    if (result.stop) break;
  }
  process.stdout.write(output.length > 0 ? `${output.join("\n")}\n` : "");
}

runStream(fs.readFileSync(0, "utf8"));
