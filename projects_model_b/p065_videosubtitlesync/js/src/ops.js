// Stateful mutation operations with validation and journal policy.
const {
  FIELD_ORDER, MIN_CUES, MAX_CUES, MIN_OFFSET, MAX_OFFSET,
  MIN_CONFIDENCE, MAX_CONFIDENCE, createTrack, cloneTrack,
  computeScore, classifyStatus, trackInvariant,
} = require("./domain");
const { decodeId, decodeInt, decodeLang } = require("./lexer");

const REG_KEYS = ["id", "lang", "cues", "offset", "confidence"];
const UPD_KEYS = ["id", "lang", "cues", "offset", "confidence"];
const REM_KEYS = ["id"];
const ROLL_KEYS = ["steps"];

function fail(error) {
  return { ok: false, error };
}

function succeed(lines) {
  return { ok: true, lines };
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

function applyField(track, key, raw) {
  let decoded;
  if (key === "lang") {
    decoded = decodeLang(raw);
    if (!decoded.ok) return decoded.error;
    track.lang = decoded.value;
    return null;
  }
  if (key === "cues") decoded = decodeInt(raw, MIN_CUES, MAX_CUES);
  else if (key === "offset") decoded = decodeInt(raw, MIN_OFFSET, MAX_OFFSET);
  else decoded = decodeInt(raw, MIN_CONFIDENCE, MAX_CONFIDENCE);
  if (!decoded.ok) return decoded.error;
  track[key] = decoded.value;
  return null;
}

function createOperationEngine(registry, journal) {
  function register(pairs) {
    const unknown = unknownKey(pairs, REG_KEYS);
    if (unknown) return fail(unknown);
    if (pairs.length < 5) return fail("MISSING_ARG");
    if (pairs.length > 5) return fail("EXTRA_ARG");
    const args = collect(pairs);
    const id = decodeId(args.id);
    if (!id.ok) return fail(id.error);
    const lang = decodeLang(args.lang);
    if (!lang.ok) return fail(lang.error);
    const cues = decodeInt(args.cues, MIN_CUES, MAX_CUES);
    if (!cues.ok) return fail(cues.error);
    const offset = decodeInt(args.offset, MIN_OFFSET, MAX_OFFSET);
    if (!offset.ok) return fail(offset.error);
    const confidence = decodeInt(args.confidence, MIN_CONFIDENCE, MAX_CONFIDENCE);
    if (!confidence.ok) return fail(confidence.error);
    if (registry.exists(id.value)) return fail("EXISTS");
    const track = createTrack(id.value, lang.value, cues.value, offset.value, confidence.value);
    if (!trackInvariant(track)) return fail("RANGE");
    journal.record(registry);
    registry.add(track);
    return succeed([`OK REGISTER id=${track.id} score=${computeScore(track)} status=${classifyStatus(track)}`]);
  }

  function update(pairs) {
    const unknown = unknownKey(pairs, UPD_KEYS);
    if (unknown) return fail(unknown);
    const args = collect(pairs);
    if (!Object.prototype.hasOwnProperty.call(args, "id") || pairs.length === 1) {
      return fail("MISSING_ARG");
    }
    const id = decodeId(args.id);
    if (!id.ok) return fail(id.error);
    const current = registry.get(id.value);
    if (current === null) return fail("NOT_FOUND");
    const updated = cloneTrack(current);
    for (const field of FIELD_ORDER) {
      if (Object.prototype.hasOwnProperty.call(args, field)) {
        const error = applyField(updated, field, args[field]);
        if (error) return fail(error);
      }
    }
    journal.record(registry);
    registry.put(updated);
    return succeed([`OK UPDATE id=${updated.id} score=${computeScore(updated)} status=${classifyStatus(updated)}`]);
  }

  function remove(pairs) {
    const unknown = unknownKey(pairs, REM_KEYS);
    if (unknown) return fail(unknown);
    if (pairs.length < 1) return fail("MISSING_ARG");
    if (pairs.length > 1) return fail("EXTRA_ARG");
    const id = decodeId(pairs[0].value);
    if (!id.ok) return fail(id.error);
    if (!registry.exists(id.value)) return fail("NOT_FOUND");
    journal.record(registry);
    registry.remove(id.value);
    return succeed([`OK REMOVE id=${id.value} remaining=${registry.count()}`]);
  }

  function rollback(pairs) {
    const unknown = unknownKey(pairs, ROLL_KEYS);
    if (unknown) return fail(unknown);
    if (pairs.length < 1) return fail("MISSING_ARG");
    if (pairs.length > 1) return fail("EXTRA_ARG");
    const steps = decodeInt(pairs[0].value, 1, 50);
    if (!steps.ok) return fail(steps.error);
    if (!journal.canRollback(steps.value)) return fail("ROLLBACK_DEPTH");
    const count = journal.rollback(registry, steps.value);
    return succeed([`OK ROLLBACK steps=${steps.value} tracks=${count}`]);
  }

  function execute(command, pairs) {
    if (command === "REGISTER") return register(pairs);
    if (command === "UPDATE") return update(pairs);
    if (command === "REMOVE") return remove(pairs);
    return rollback(pairs);
  }

  return { execute };
}

module.exports = { createOperationEngine };
