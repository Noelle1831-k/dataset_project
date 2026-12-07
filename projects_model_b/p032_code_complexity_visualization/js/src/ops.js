// Stateful command engine built on registry, journal and search factories.
const { buildSnippet, revisedSnippet, snapshotOf, validId } = require("./domain");
const { ParseError, parseUnsigned, parseChoice, ensureKeys, parseMetrics } = require("./lexer");
const { buildFilter, buildLeaderboard, filterItems, rankedItems } = require("./search");
const { renderFilter, renderLeaderboard, renderReport } = require("./metrics");

function createEngine(registry, journal) {
  function register(pairs) {
    ensureKeys(pairs, ["id", "lang", "loc", "cyclo", "depth", "dup"],
      ["id", "lang", "loc", "cyclo", "depth", "dup"]);
    if (!validId(pairs.id)) throw new ParseError("ARG");
    const lang = parseChoice(pairs.lang, ["c", "cpp", "js", "py"]);
    const values = parseMetrics(pairs);
    if (values.dup > values.loc) throw new ParseError("ARG");
    if (registry.contains(pairs.id)) return { ok: false, lines: ["ERR DUP_ID"] };
    const snippet = buildSnippet(pairs.id, lang, values, registry.nextSeq());
    registry.put(snippet);
    journal.record("register", snippet.ident, null);
    return { ok: true, lines: [`OK REGISTER id=${snippet.ident} risk=${snippet.risk} grade=${snippet.grade}`] };
  }

  function update(pairs) {
    ensureKeys(pairs, ["id", "loc", "cyclo", "depth", "dup"], ["id"]);
    if (!validId(pairs.id)) throw new ParseError("ARG");
    const current = registry.get(pairs.id);
    if (current === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
    const changes = parseMetrics(pairs, true);
    const mergedDup = "dup" in changes ? changes.dup : current.dup;
    const mergedLoc = "loc" in changes ? changes.loc : current.loc;
    if (mergedDup > mergedLoc) throw new ParseError("ARG");
    const before = snapshotOf(current);
    const snippet = revisedSnippet(current, changes);
    registry.put(snippet);
    journal.record("update", snippet.ident, before);
    return { ok: true, lines: [`OK UPDATE id=${snippet.ident} risk=${snippet.risk} grade=${snippet.grade}`] };
  }

  function remove(pairs) {
    ensureKeys(pairs, ["id"], ["id"]);
    if (!validId(pairs.id)) throw new ParseError("ARG");
    const current = registry.get(pairs.id);
    if (current === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
    const before = snapshotOf(current);
    registry.remove(pairs.id);
    journal.record("remove", pairs.id, before);
    return { ok: true, lines: [`OK REMOVE id=${pairs.id}`] };
  }

  function rollback(pairs) {
    ensureKeys(pairs, ["steps"]);
    const steps = parseUnsigned(pairs.steps || "1", 1, 1000);
    if (journal.depth() === 0) return { ok: false, lines: ["ERR EMPTY"] };
    const reverted = journal.rollback(registry, steps);
    return { ok: true, lines: [`OK ROLLBACK reverted=${reverted} remaining=${journal.depth()}`] };
  }

  function filter(pairs) {
    const criteria = buildFilter(pairs);
    return { ok: true, lines: renderFilter(filterItems(registry.allItems(), criteria)) };
  }

  function leaderboard(pairs) {
    const [metric, top, order] = buildLeaderboard(pairs);
    return { ok: true, lines: renderLeaderboard(rankedItems(registry.allItems(), metric, order, top), metric, top, order) };
  }

  function report(pairs) {
    ensureKeys(pairs, []);
    return { ok: true, lines: renderReport(registry.allItems()) };
  }

  const handlers = { REGISTER: register, UPDATE: update, REMOVE: remove,
    ROLLBACK: rollback, FILTER: filter, LEADERBOARD: leaderboard, REPORT: report };

  function execute(command, pairs) {
    const handler = handlers[command];
    if (handler === undefined) return { ok: false, lines: ["ERR CMD"], stop: false };
    try {
      const result = handler(pairs);
      return { ...result, stop: false };
    } catch (error) {
      if (error instanceof ParseError) {
        return { ok: false, lines: [`ERR ${error.code}`], stop: false };
      }
      throw error;
    }
  }

  return { execute };
}

module.exports = { createEngine };
