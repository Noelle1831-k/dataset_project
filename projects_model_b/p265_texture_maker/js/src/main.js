const fs = require("fs");
const { ProtocolError, tokenize, decodeId, toInt } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOps } = require("./ops");
const { parseMetric, METRICS } = require("./search");
const { reportLines, leaderboardLines } = require("./metrics");

function dispatch(engine, registry, cmd, args) {
  if (cmd === "CREATE") return engine.create(args);
  if (cmd === "BRUSH") return engine.brush(args);
  if (cmd === "NOISE") return engine.noise(args);
  if (cmd === "BLEND") return engine.blend(args);
  if (cmd === "ROLLBACK") return engine.rollback(args);
  if (cmd === "REPORT") {
    const texture = registry.get(decodeId(args[0]));
    return reportLines(texture, engine.depth(texture));
  }
  const metric = parseMetric(args[0], METRICS);
  if (metric === null) throw new ProtocolError("ARG");
  return leaderboardLines(registry.all(), metric, toInt(args[1], 1, 20));
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = Object.assign(createOps(registry, journal), { depth: (texture) => journal.depth(texture) });
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (line === "") continue;
    try {
      const parsed = tokenize(line);
      if (parsed === null) continue;
      if (parsed.cmd === "EXIT" || parsed.cmd === "QUIT") {
        output.push("BYE");
        break;
      }
      output.push(...dispatch(engine, registry, parsed.cmd, parsed.args));
    } catch (error) {
      output.push(`ERR ${error instanceof ProtocolError ? error.code : "INTERNAL"}`);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

if (require.main === module) main();
module.exports = { run };
