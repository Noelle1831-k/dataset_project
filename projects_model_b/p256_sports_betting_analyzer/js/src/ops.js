"use strict";
const { TokenError, parseInteger, parseText, parseChoice } = require("./lexer");
const {
  STATUS_OPEN, STATUS_SETTLED, STATUS_VOID, STATUSES, buildMatch,
  applyFields, edges, modelProbabilities, recommended,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { filterRecords, leaderboard, topEdge, topProbability } = require("./search");
const { summarize, renderReport, renderFilterRow } = require("./metrics");

const SORTS = ["id", "prob", "edge"];
const MODES = ["filter", "board", "report"];
const hasOwn = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function only(tokens, allowed) {
  for (const key of Object.keys(tokens)) {
    if (!allowed.includes(key)) throw new TokenError("BAD_ARG");
  }
}

function matchId(tokens) {
  if (!hasOwn(tokens, "id")) throw new TokenError("BAD_ARG");
  return parseText(tokens.id);
}

function createEngine() {
  const repository = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    const match = buildMatch(tokens);
    if (repository.contains(match.matchId)) throw new TokenError("DUPLICATE");
    journal.capture(repository.snapshot());
    repository.add(match);
    return ["OK REGISTER id=" + match.matchId + " total=" + repository.size()];
  }

  function update(tokens) {
    const target = matchId(tokens);
    const fields = {};
    for (const [key, value] of Object.entries(tokens)) {
      if (key !== "id") fields[key] = value;
    }
    if (Object.keys(fields).length === 0) throw new TokenError("BAD_ARG");
    const current = repository.get(target);
    if (current.status === STATUS_SETTLED) throw new TokenError("CONFLICT");
    const incoming = hasOwn(fields, "status") ? fields.status : current.status;
    if (!STATUSES.includes(incoming)) throw new TokenError("BAD_ARG");
    if (incoming === STATUS_SETTLED && current.status !== STATUS_OPEN) {
      throw new TokenError("CONFLICT");
    }
    const revised = applyFields(current, fields);
    journal.capture(repository.snapshot());
    const updated = repository.replace(revised);
    return ["OK UPDATE id=" + updated.matchId + " status=" + updated.status +
      " rev=" + updated.revision];
  }

  function remove(tokens) {
    const target = matchId(tokens);
    repository.get(target);
    journal.capture(repository.snapshot());
    repository.remove(target);
    return ["OK REMOVE id=" + target + " total=" + repository.size()];
  }

  function evaluate(tokens) {
    only(tokens, ["id", "stake"]);
    const match = repository.get(matchId(tokens));
    const stake = parseInteger(hasOwn(tokens, "stake") ? tokens.stake : "100", 0, 100000);
    const probs = modelProbabilities(match);
    const edgeValues = edges(match);
    const pick = recommended(match);
    const selected = edgeValues[["HOME", "DRAW", "AWAY"].indexOf(pick)];
    return ["OK EVAL id=" + match.matchId + " home=" + probs[0] + " draw=" +
      probs[1] + " away=" + probs[2] + " pick=" + pick + " edge=" + selected +
      " stake=" + stake];
  }

  function query(tokens) {
    const mode = parseChoice(hasOwn(tokens, "mode") ? tokens.mode : "filter", MODES);
    if (mode === "report") {
      only(tokens, ["mode"]);
      if (repository.size() === 0) throw new TokenError("EMPTY");
      return [renderReport(summarize(repository.all()))];
    }
    if (mode === "board") {
      only(tokens, ["mode", "league", "k"]);
      const league = hasOwn(tokens, "league") ? parseText(tokens.league) : null;
      const k = parseInteger(hasOwn(tokens, "k") ? tokens.k : "5", 1, 10);
      const rows = leaderboard(repository.all(), league, k);
      const lines = rows.map((match, index) => "ROW rank=" + (index + 1) +
        " id=" + match.matchId + " edge=" + topEdge(match) +
        " prob=" + topProbability(match));
      return lines.concat(["OK QUERY count=" + rows.length]);
    }
    only(tokens, ["mode", "league", "status", "sort", "limit"]);
    const league = hasOwn(tokens, "league") ? parseText(tokens.league) : null;
    const status = hasOwn(tokens, "status") ? parseChoice(tokens.status, STATUSES) : null;
    const sort = parseChoice(hasOwn(tokens, "sort") ? tokens.sort : "id", SORTS);
    const limit = parseInteger(hasOwn(tokens, "limit") ? tokens.limit : "64", 1, 64);
    const rows = filterRecords(repository.all(), league, status, sort, limit);
    const lines = rows.map((match) => renderFilterRow(match, topProbability(match), topEdge(match)));
    return lines.concat(["OK QUERY count=" + rows.length]);
  }

  function rollback(tokens) {
    only(tokens, ["steps"]);
    const steps = parseInteger(hasOwn(tokens, "steps") ? tokens.steps : "1", 1, 32);
    const result = journal.rewind(steps);
    repository.restore(result.state);
    return ["OK ROLLBACK steps=" + result.actual + " total=" + repository.size()];
  }

  return { register, update, remove, evaluate, query, rollback };
}

module.exports = { createEngine, only, matchId, SORTS, MODES };
