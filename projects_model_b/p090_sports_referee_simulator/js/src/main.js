// Command router and stdin -> stdout loop for the referee simulator.
const fs = require("fs");
const domain = require("./domain");
const { LexError, splitLine, decodePairs, decodeInt, decodeTeam, decodeChoice } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearchIndex } = require("./search");
const { evaluateMetrics } = require("./metrics");

const INIT_KEYS = ["home", "away", "mode"];
const STEP_KEYS = ["n"];
const FLAG_KEYS = ["team", "kind"];
const QUERY_KEYS = ["filter", "value"];

function createApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const search = createSearchIndex(journal);
  const metrics = evaluateMetrics(registry);
  return { registry, journal, engine, search, metrics };
}

function handleQuery(app, tokens) {
  const fields = decodePairs(tokens, QUERY_KEYS);
  const field = decodeChoice(fields, "filter", ["KIND", "TEAM", "MODE"]);
  const value = fields.value;
  if (value === undefined) {
    throw new LexError("ARG", "value");
  }
  if (!app.engine.attached()) {
    throw new LexError("STATE", "no match");
  }
  const probe = field === "TEAM" ? value.toLowerCase() : value.toUpperCase();
  if (!app.search.matches(field.toLowerCase(), probe, app.registry)) {
    throw new LexError("ARG", value);
  }
  const hits = app.search.count(field.toLowerCase(), probe);
  return [app.metrics.renderQuery(hits, field.toLowerCase(), probe)];
}

function handle(app, raw) {
  const parsed = splitLine(raw);
  if (parsed === null) {
    return { ok: true, lines: [], stop: false };
  }
  const { word, tokens } = parsed;
  try {
    if (word === "EXIT" || word === "QUIT") {
      return { ok: true, lines: [], stop: true };
    }
    if (word === "INIT") {
      const fields = decodePairs(tokens, INIT_KEYS);
      const home = decodeTeam(fields, "home");
      const away = decodeTeam(fields, "away");
      const mode = decodeChoice(fields, "mode", domain.MODES);
      return { ok: true, lines: [app.engine.initMatch(home, away, mode)], stop: false };
    }
    if (word === "STEP") {
      const fields = decodePairs(tokens, STEP_KEYS);
      return { ok: true, lines: [app.engine.step(decodeInt(fields, "n", 1, 50))], stop: false };
    }
    if (word === "FLAG") {
      const fields = decodePairs(tokens, FLAG_KEYS);
      const team = decodeTeam(fields, "team");
      const kind = decodeChoice(fields, "kind", Object.keys(domain.FLAG_KINDS));
      return { ok: true, lines: [app.engine.flag(team, kind)], stop: false };
    }
    if (word === "UNDO") {
      return { ok: true, lines: [app.engine.undo()], stop: false };
    }
    if (word === "STATE") {
      return { ok: true, lines: [app.engine.state()], stop: false };
    }
    if (word === "STATS") {
      if (!app.engine.attached()) {
        throw new LexError("STATE", "no match");
      }
      return { ok: true, lines: [app.metrics.renderStats(app.engine.getMatch(), app.journal)], stop: false };
    }
    if (word === "QUERY") {
      return { ok: true, lines: handleQuery(app, tokens), stop: false };
    }
    throw new LexError("SYNTAX", word);
  } catch (err) {
    const code = err instanceof LexError ? err.code : "SYNTAX";
    return { ok: false, lines: [`ERR ${code}`], stop: false };
  }
}

function run(text) {
  const app = createApp();
  const lines = [];
  const rows = String(text).split(/\r?\n/);
  for (const raw of rows) {
    const result = handle(app, raw);
    for (const line of result.lines) {
      lines.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  return lines;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { createApp, handle, run, main };
