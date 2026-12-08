"use strict";
const {
  makeCue, makeVideo, fits, installCue, removeCue, cueAt,
} = require("./domain");
const { onlyKeys, parseIntStrict, requireKeys, validTag } = require("./lexer");

function createEngine(registry, journal) {
  const failed = (error) => ({ ok: false, error });

  function invert(entry) {
    if (entry.kind === "reg") {
      registry.remove(entry.vid);
      return null;
    }
    const found = registry.require(entry.vid);
    if (found.error) return "STATE";
    const video = found.video;
    if (entry.kind === "cap") {
      if (removeCue(video, entry.cue.startMs) === undefined) return "STATE";
    } else if (entry.kind === "rev") {
      const cue = cueAt(video, entry.startMs);
      if (cue === undefined) return "STATE";
      cue.text = entry.old;
    } else if (entry.kind === "rem") {
      if (installCue(video, makeCue(entry.cue.startMs, entry.cue.durMs, entry.cue.text))) {
        return "STATE";
      }
    }
    return null;
  }

  function register(pairs) {
    const problem = onlyKeys(pairs, ["vid", "dur_ms", "lang"]) ||
      requireKeys(pairs, ["vid", "dur_ms", "lang"]);
    if (problem) return failed(problem);
    if (!validTag(pairs.vid) || !validTag(pairs.lang, 12)) return failed("ARG");
    const duration = parseIntStrict(pairs.dur_ms, 1, 3600000);
    if (duration.error) return failed(duration.error);
    const video = makeVideo(pairs.vid, duration.value, pairs.lang);
    const addError = registry.add(video);
    if (addError) return failed(addError);
    journal.record({ kind: "reg", vid: video.vid });
    return { ok: true, line: "OK REGISTER " + video.vid };
  }

  function caption(pairs) {
    const problem = onlyKeys(pairs, ["vid", "start_ms", "dur_ms", "text"]) ||
      requireKeys(pairs, ["vid", "start_ms", "dur_ms", "text"]);
    if (problem) return failed(problem);
    const found = registry.require(pairs.vid);
    if (found.error) return failed(found.error);
    const start = parseIntStrict(pairs.start_ms, 0, 3600000);
    if (start.error) return failed(start.error);
    const duration = parseIntStrict(pairs.dur_ms, 1, 3600000);
    if (duration.error) return failed(duration.error);
    if (!validTag(pairs.text, 40)) return failed("ARG");
    const cue = makeCue(start.value, duration.value, pairs.text);
    if (!fits(found.video, cue)) return failed("RANGE");
    const installError = installCue(found.video, cue);
    if (installError) return failed(installError);
    journal.record({ kind: "cap", vid: found.video.vid, cue });
    return { ok: true, line: `OK CAPTION ${found.video.vid} ${cue.startMs} ${cue.startMs + cue.durMs}` };
  }

  function revise(pairs) {
    const problem = onlyKeys(pairs, ["vid", "start_ms", "text"]) ||
      requireKeys(pairs, ["vid", "start_ms", "text"]);
    if (problem) return failed(problem);
    const found = registry.require(pairs.vid);
    if (found.error) return failed(found.error);
    const start = parseIntStrict(pairs.start_ms, 0, 3600000);
    if (start.error) return failed(start.error);
    if (!validTag(pairs.text, 40)) return failed("ARG");
    const cue = cueAt(found.video, start.value);
    if (cue === undefined) return failed("NOT_FOUND");
    const old = cue.text;
    cue.text = pairs.text;
    journal.record({ kind: "rev", vid: found.video.vid, startMs: start.value, old });
    return { ok: true, line: `OK REVISE ${found.video.vid} ${start.value}` };
  }

  function remove(pairs) {
    const problem = onlyKeys(pairs, ["vid", "start_ms"]) ||
      requireKeys(pairs, ["vid", "start_ms"]);
    if (problem) return failed(problem);
    const found = registry.require(pairs.vid);
    if (found.error) return failed(found.error);
    const start = parseIntStrict(pairs.start_ms, 0, 3600000);
    if (start.error) return failed(start.error);
    const cue = removeCue(found.video, start.value);
    if (cue === undefined) return failed("NOT_FOUND");
    journal.record({ kind: "rem", vid: found.video.vid, cue });
    return { ok: true, line: `OK REMOVE ${found.video.vid} ${start.value}` };
  }

  function rollback(pairs) {
    const problem = onlyKeys(pairs, ["steps"]) || requireKeys(pairs, ["steps"]);
    if (problem) return failed(problem);
    const steps = parseIntStrict(pairs.steps, 0, 1000000);
    if (steps.error) return failed(steps.error);
    const result = journal.rollback(steps.value, invert);
    if (result.error) return failed(result.error);
    return { ok: true, line: `OK ROLLBACK ${result.applied}` };
  }

  function report(pairs) {
    const problem = onlyKeys(pairs, ["vid"]) || requireKeys(pairs, ["vid"]);
    if (problem) return failed(problem);
    const found = registry.require(pairs.vid);
    if (found.error) return failed(found.error);
    return { ok: true, data: found.video };
  }

  return { register, caption, revise, remove, rollback, report };
}

module.exports = { createEngine };
