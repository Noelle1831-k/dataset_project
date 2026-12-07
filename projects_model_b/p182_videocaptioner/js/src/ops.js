"use strict";

const {
  COLORS, MAX_CONF, MAX_DURATION_MS, MAX_SIZE, MIN_CONF, MIN_SIZE,
  ORDERS, SORTS, makeCue, cloneCue, cueCount, sortedStarts,
} = require("./domain");
const { createJournal } = require("./journal");
const {
  InputError, decodeChoice, decodeId, decodeInt, decodeLang, decodeText,
} = require("./lexer");
const { aggregate, cueLine, rankLine, summaryLine, trackLine } = require("./metrics");
const { createRegistry } = require("./registry");
const { createFilterSpec, selectCues, rankTracks, durationTotal } = require("./search");

function shape(pairs, required, optional) {
  const allowed = required.concat(optional);
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) {
      throw new InputError("ARG");
    }
  }
  for (const key of required) {
    if (!Object.hasOwn(pairs, key)) {
      throw new InputError("ARG");
    }
  }
}

function bounded(pairs, key, low, high) {
  return decodeInt(pairs[key], low, high);
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(pairs) {
    shape(pairs, ["id", "lang", "duration_ms"], []);
    const trackId = decodeId(pairs.id);
    const lang = decodeLang(pairs.lang);
    const durationMs = bounded(pairs, "duration_ms", 1, MAX_DURATION_MS);
    const track = registry.addTrack(trackId, lang, durationMs);
    journal.record("REGISTER", trackId);
    return [`OK REGISTER track=${track.trackId} lang=${track.lang} ` +
      `duration_ms=${track.durationMs} order=${track.order}`];
  }

  function caption(pairs) {
    shape(
      pairs,
      ["track", "start", "end", "text", "size", "color", "confidence"],
      [],
    );
    const trackId = decodeId(pairs.track);
    const start = bounded(pairs, "start", 0, MAX_DURATION_MS - 1);
    const end = bounded(pairs, "end", 1, MAX_DURATION_MS);
    const text = decodeText(pairs.text);
    const size = bounded(pairs, "size", MIN_SIZE, MAX_SIZE);
    const color = decodeChoice(pairs.color, COLORS);
    const confidence = bounded(pairs, "confidence", MIN_CONF, MAX_CONF);
    const track = registry.find(trackId);
    if (end <= start || end > track.durationMs) {
      throw new InputError("ARG");
    }
    const cue = makeCue(start, end, text, size, color, confidence);
    registry.addCue(trackId, cue);
    journal.record("CAPTION", trackId, cloneCue(cue));
    return [`OK CAPTION track=${trackId} start=${start} end=${end} ` +
      `conf=${confidence} cues=${cueCount(track)}`];
  }

  function update(pairs) {
    const optional = ["end", "text", "size", "color", "confidence"];
    shape(pairs, ["track", "start"], optional);
    if (!optional.some((key) => Object.hasOwn(pairs, key))) {
      throw new InputError("ARG");
    }
    const trackId = decodeId(pairs.track);
    const start = bounded(pairs, "start", 0, MAX_DURATION_MS - 1);
    const track = registry.find(trackId);
    const cue = track.cues[start];
    if (cue === undefined) {
      throw new InputError("NOTFOUND");
    }
    const previous = cloneCue(cue);
    let end = cue.endMs;
    let text = cue.text;
    let size = cue.size;
    let color = cue.color;
    let confidence = cue.confidence;
    if (Object.hasOwn(pairs, "end")) {
      end = bounded(pairs, "end", 1, MAX_DURATION_MS);
      if (end <= start || end > track.durationMs) {
        throw new InputError("ARG");
      }
    }
    if (Object.hasOwn(pairs, "text")) {
      text = decodeText(pairs.text);
    }
    if (Object.hasOwn(pairs, "size")) {
      size = bounded(pairs, "size", MIN_SIZE, MAX_SIZE);
    }
    if (Object.hasOwn(pairs, "color")) {
      color = decodeChoice(pairs.color, COLORS);
    }
    if (Object.hasOwn(pairs, "confidence")) {
      confidence = bounded(pairs, "confidence", MIN_CONF, MAX_CONF);
    }
    const replacement = makeCue(start, end, text, size, color, confidence);
    registry.putCue(track, replacement);
    journal.record("UPDATE", trackId, null, previous);
    return [`OK UPDATE track=${trackId} start=${start} end=${end} ` +
      `conf=${confidence} cues=${cueCount(track)}`];
  }

  function remove(pairs) {
    shape(pairs, ["track", "start"], []);
    const trackId = decodeId(pairs.track);
    const start = bounded(pairs, "start", 0, MAX_DURATION_MS - 1);
    const result = registry.removeCue(trackId, start);
    journal.record("REMOVE", trackId, cloneCue(result.cue));
    return [`OK REMOVE track=${trackId} start=${start} cues=${cueCount(result.track)}`];
  }

  function rollback(pairs) {
    shape(pairs, ["steps"], []);
    const steps = bounded(pairs, "steps", 1, 1000000000);
    const entries = journal.rewind(steps);
    for (const entry of entries) {
      if (entry.kind === "REGISTER") {
        registry.removeTrack(entry.trackId);
      } else if (entry.kind === "CAPTION") {
        registry.removeCue(entry.trackId, entry.cue.startMs);
      } else if (entry.kind === "UPDATE") {
        registry.restoreCue(entry.trackId, entry.previous);
      } else if (entry.kind === "REMOVE") {
        registry.restoreCue(entry.trackId, entry.cue);
      }
    }
    return [`OK ROLLBACK steps=${steps} journal=${journal.size()} ` +
      `tracks=${registry.trackCount()} cues=${registry.totalCueCount()}`];
  }

  function filter(pairs) {
    const optional = [
      "track", "lang", "color", "min_conf", "max_conf",
      "min_duration", "sort", "order", "limit",
    ];
    shape(pairs, [], optional);
    const spec = createFilterSpec();
    if (Object.hasOwn(pairs, "track")) {
      spec.trackId = decodeId(pairs.track);
      registry.find(spec.trackId);
    }
    if (Object.hasOwn(pairs, "lang")) {
      spec.lang = decodeLang(pairs.lang);
    }
    if (Object.hasOwn(pairs, "color")) {
      spec.color = decodeChoice(pairs.color, COLORS);
    }
    if (Object.hasOwn(pairs, "min_conf")) {
      spec.minConf = bounded(pairs, "min_conf", MIN_CONF, MAX_CONF);
    }
    if (Object.hasOwn(pairs, "max_conf")) {
      spec.maxConf = bounded(pairs, "max_conf", MIN_CONF, MAX_CONF);
    }
    if (Object.hasOwn(pairs, "min_duration")) {
      spec.minDuration = bounded(pairs, "min_duration", 0, MAX_DURATION_MS);
    }
    if (Object.hasOwn(pairs, "sort")) {
      spec.sortKey = decodeChoice(pairs.sort, SORTS);
    }
    if (Object.hasOwn(pairs, "order")) {
      spec.order = decodeChoice(pairs.order, ORDERS);
    }
    if (Object.hasOwn(pairs, "limit")) {
      spec.limit = bounded(pairs, "limit", 1, 1000);
    }
    if (spec.minConf > spec.maxConf) {
      throw new InputError("ARG");
    }
    const result = selectCues(registry, spec);
    const lines = [`OK FILTER matched=${result.matched} shown=${result.rows.length}`];
    for (const [track, cue] of result.rows) {
      lines.push(cueLine(track, cue));
    }
    return lines;
  }

  function report(pairs) {
    shape(pairs, [], ["track", "top"]);
    if (Object.hasOwn(pairs, "track") && Object.hasOwn(pairs, "top")) {
      throw new InputError("ARG");
    }
    if (Object.hasOwn(pairs, "track")) {
      const trackId = decodeId(pairs.track);
      const track = registry.find(trackId);
      const values = Object.keys(track.cues).map((key) => track.cues[key].confidence);
      const agg = aggregate(values);
      const lines = [trackLine(track, agg)];
      for (const start of sortedStarts(track)) {
        lines.push(cueLine(track, track.cues[start]));
      }
      return lines;
    }
    let top = 5;
    if (Object.hasOwn(pairs, "top")) {
      top = bounded(pairs, "top", 1, 10);
    }
    const allPairs = registry.allCues();
    const values = allPairs.map(([, cue]) => cue.confidence);
    const agg = aggregate(values);
    const lines = [
      summaryLine(
        registry.trackCount(),
        allPairs.length,
        durationTotal(allPairs),
        agg,
      ),
    ];
    let position = 1;
    for (const track of rankTracks(registry, top)) {
      lines.push(rankLine(position, track));
      position += 1;
    }
    return lines;
  }

  return { register, caption, update, remove, rollback, filter, report };
}

module.exports = { createEngine };
