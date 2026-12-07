/* NoteSync+ stdin/stdout table router. */
const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

const SORTS = new Set(["words", "id", "version"]);
const ORDERS = new Set(["asc", "desc"]);

function has(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function handleFilter(tokens, registry) {
  const fields = lexer.parseOptions(tokens,
    new Set(["owner", "tag", "min_words", "sort", "order", "top"]));
  const owner = has(fields, "owner") ? lexer.parseIdentifier(fields.owner) : null;
  const tag = has(fields, "tag") ? lexer.parseIdentifier(fields.tag) : null;
  const minimum = has(fields, "min_words")
    ? lexer.parseInteger(fields.min_words, 0, lexer.MAX_WORDS) : null;
  const sortKey = (fields.sort || "words").toLowerCase();
  const order = (fields.order || "desc").toLowerCase();
  if (!SORTS.has(sortKey) || !ORDERS.has(order)) throw new lexer.Fail("ARG");
  const top = has(fields, "top")
    ? lexer.parseInteger(fields.top, 1, lexer.MAX_TOP) : null;
  const rows = search.filterNotes(registry.activeNotes(), owner, tag,
    minimum, sortKey, order, top);
  return [metrics.formatFilter(rows.length), ...rows.map(metrics.formatNote)];
}

function handleReport(tokens, registry, journal) {
  const fields = lexer.parseOptions(tokens, new Set(["id", "top"]));
  if (has(fields, "id") && has(fields, "top")) throw new lexer.Fail("ARG");
  const active = registry.activeNotes();
  if (has(fields, "id")) {
    const noteId = lexer.parseIdentifier(fields.id);
    const note = registry.lookup(noteId, true);
    return [metrics.formatNote(note),
      ...journal.revisions(noteId).map(metrics.formatHistory)];
  }
  const rankLimit = has(fields, "top")
    ? lexer.parseInteger(fields.top, 1, lexer.MAX_TOP) : 5;
  const ranks = metrics.formatRanks(
    search.ownerLeaderboard(active, rankLimit), rankLimit);
  if (has(fields, "top")) return ranks;
  return [metrics.formatStats(active, registry.counters().deleted), ...ranks];
}

function dispatch(parsed, engine, registry, journal) {
  const { command, tokens } = parsed;
  if (command === "CREATE") {
    const args = lexer.parseExact(tokens, 4);
    return { lines: [engine.create(lexer.parseIdentifier(args[0]),
      lexer.parseIdentifier(args[1]),
      lexer.parseInteger(args[2], 0, lexer.MAX_WORDS),
      lexer.parseIdentifier(args[3]))] };
  }
  if (command === "EDIT") {
    const args = lexer.parseExact(tokens, 3);
    return { lines: [engine.edit(lexer.parseIdentifier(args[0]),
      lexer.parseInteger(args[1], -lexer.MAX_WORDS, lexer.MAX_WORDS),
      lexer.parseIdentifier(args[2]))] };
  }
  if (command === "SHARE") {
    const args = lexer.parseExact(tokens, 2);
    return { lines: [engine.share(lexer.parseIdentifier(args[0]),
      lexer.parseIdentifier(args[1]))] };
  }
  if (command === "REMOVE") {
    return { lines: [engine.remove(lexer.parseIdentifier(
      lexer.parseExact(tokens, 1)[0]))] };
  }
  if (command === "RESTORE") {
    const args = lexer.parseExact(tokens, 2);
    return { lines: [engine.restore(lexer.parseIdentifier(args[0]),
      lexer.parseInteger(args[1], 1, lexer.MAX_WORDS))] };
  }
  if (command === "FILTER") return { lines: handleFilter(tokens, registry) };
  if (command === "REPORT") return { lines: handleReport(tokens, registry, journal) };
  throw new lexer.Fail("SYNTAX");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const parsed = lexer.tokenize(raw);
    if (!parsed) continue;
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      if (parsed.tokens.length > 0) {
        console.log("ERR ARG");
        continue;
      }
      break;
    }
    try {
      const result = dispatch(parsed, engine, registry, journal);
      for (const line of result.lines) console.log(line);
    } catch (error) {
      console.log(error instanceof lexer.Fail ? `ERR ${error.code}` : "ERR STATE");
    }
  }
}

run();
