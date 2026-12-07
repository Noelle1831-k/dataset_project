// Predicate scans, deterministic multi-key sorting, and top-K tables.
const {
  MAX_CONFIDENCE, MIN_CONFIDENCE, MAX_OFFSET, MIN_OFFSET, computeScore,
} = require("./domain");
const { decodeId, decodeInt, decodeLang } = require("./lexer");
const { formatTrack } = require("./metrics");

const FILTER_KEYS = ["id", "lang", "min_conf", "max_conf", "min_offset", "max_offset"];
const RANK_KEYS = ["metric", "limit", "lang"];
const METRICS = ["score", "confidence", "offset"];

function fail(error) {
  return { ok: false, error };
}

function unknownKey(pairs, allowed) {
  for (const pair of pairs) {
    if (!allowed.includes(pair.key)) return "UNKNOWN_KEY";
  }
  return null;
}

function collect(pairs) {
  const args = {};
  for (const pair of pairs) args[pair.key] = pair.value;
  return args;
}

function filterTracks(registry, pairs) {
  const unknown = unknownKey(pairs, FILTER_KEYS);
  if (unknown) return fail(unknown);
  if (pairs.length === 0) return fail("MISSING_ARG");
  const args = collect(pairs);
  const filters = {};
  if (Object.prototype.hasOwnProperty.call(args, "id")) {
    const decoded = decodeId(args.id);
    if (!decoded.ok) return fail(decoded.error);
    filters.id = decoded.value;
  }
  if (Object.prototype.hasOwnProperty.call(args, "lang")) {
    const decoded = decodeLang(args.lang);
    if (!decoded.ok) return fail(decoded.error);
    filters.lang = decoded.value;
  }
  const numeric = [
    ["min_conf", MIN_CONFIDENCE, MAX_CONFIDENCE],
    ["max_conf", MIN_CONFIDENCE, MAX_CONFIDENCE],
    ["min_offset", MIN_OFFSET, MAX_OFFSET],
    ["max_offset", MIN_OFFSET, MAX_OFFSET],
  ];
  for (const [key, low, high] of numeric) {
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      const decoded = decodeInt(args[key], low, high);
      if (!decoded.ok) return fail(decoded.error);
      filters[key] = decoded.value;
    }
  }
  const minConf = "min_conf" in filters ? filters.min_conf : MIN_CONFIDENCE;
  const maxConf = "max_conf" in filters ? filters.max_conf : MAX_CONFIDENCE;
  const minOffset = "min_offset" in filters ? filters.min_offset : MIN_OFFSET;
  const maxOffset = "max_offset" in filters ? filters.max_offset : MAX_OFFSET;
  if (minConf > maxConf || minOffset > maxOffset) return fail("RANGE");
  const matched = registry.tracks().filter((track) => {
    if ("id" in filters && track.id !== filters.id) return false;
    if ("lang" in filters && track.lang !== filters.lang) return false;
    if ("min_conf" in filters && track.confidence < filters.min_conf) return false;
    if ("max_conf" in filters && track.confidence > filters.max_conf) return false;
    if ("min_offset" in filters && track.offset < filters.min_offset) return false;
    if ("max_offset" in filters && track.offset > filters.max_offset) return false;
    return true;
  });
  const lines = [`OK FILTER matches=${matched.length}`];
  matched.forEach((track) => lines.push(formatTrack(track)));
  return { ok: true, lines };
}

function leaderboard(registry, pairs) {
  const unknown = unknownKey(pairs, RANK_KEYS);
  if (unknown) return fail(unknown);
  if (pairs.length < 2) return fail("MISSING_ARG");
  if (pairs.length > 3) return fail("EXTRA_ARG");
  const args = collect(pairs);
  if (!Object.prototype.hasOwnProperty.call(args, "metric")
      || !Object.prototype.hasOwnProperty.call(args, "limit")) {
    return fail("MISSING_ARG");
  }
  if (!METRICS.includes(args.metric)) return fail("TYPE");
  const limit = decodeInt(args.limit, 1, 50);
  if (!limit.ok) return fail(limit.error);
  let lang = null;
  if (Object.prototype.hasOwnProperty.call(args, "lang")) {
    const decoded = decodeLang(args.lang);
    if (!decoded.ok) return fail(decoded.error);
    lang = decoded.value;
  }
  const candidates = registry.tracks().filter((track) => lang === null || track.lang === lang);
  if (args.metric === "offset") {
    candidates.sort((left, right) => {
      const delta = Math.abs(left.offset) - Math.abs(right.offset);
      if (delta !== 0) return delta;
      return left.id < right.id ? -1 : 1;
    });
  } else {
    candidates.sort((left, right) => {
      const leftValue = args.metric === "score" ? computeScore(left) : left.confidence;
      const rightValue = args.metric === "score" ? computeScore(right) : right.confidence;
      const delta = rightValue - leftValue;
      if (delta !== 0) return delta;
      return left.id < right.id ? -1 : 1;
    });
  }
  const shown = candidates.slice(0, limit.value);
  const lines = [`OK LEADERBOARD metric=${args.metric} count=${shown.length}`];
  shown.forEach((track, index) => {
    const value = args.metric === "score" ? computeScore(track)
      : args.metric === "confidence" ? track.confidence : Math.abs(track.offset);
    lines.push(`${index + 1} id=${track.id} value=${value} score=${computeScore(track)}`);
  });
  return { ok: true, lines };
}

module.exports = { filterTracks, leaderboard };
