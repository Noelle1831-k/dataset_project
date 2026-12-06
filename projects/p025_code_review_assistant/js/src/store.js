"use strict";

const { runRules } = require("./algo");
const { isPySpace } = require("./parser");

// Python str.strip(): trim both ends against ASCII whitespace (incl. \v and \f).
function trimBody(text) {
  let start = 0;
  let end = text.length;
  while (start < end && isPySpace(text[start])) {
    start += 1;
  }
  while (end > start && isPySpace(text[end - 1])) {
    end -= 1;
  }
  return text.slice(start, end);
}

// Deep copy of an entry so undo records survive later in-place revisions.
function cloneEntry(ent) {
  const copy = {
    id: ent.id,
    text: ent.text,
    rev: ent.rev,
    history: [],
    report: ent.report,
  };
  for (const point of ent.history) {
    copy.history.push({ rev: point.rev, chars: point.chars, score: point.score });
  }
  return copy;
}

function nextAvailable(entries, hint) {
  let cand = hint;
  if (cand < 1) {
    cand = 1;
  }
  while (entries.has(cand)) {
    cand += 1;
  }
  return cand;
}

function makeEntry(eid, body) {
  const report = runRules(body, "py");
  const ent = { id: eid, text: body, rev: 1, history: [], report };
  ent.history.push({ rev: 1, chars: body.length, score: report.millis });
  return ent;
}

function touchEntry(ent, text) {
  const report = runRules(text, "py");
  ent.text = text;
  ent.rev += 1;
  ent.history.push({ rev: ent.rev, chars: text.length, score: report.millis });
  ent.report = report;
  return ent;
}

module.exports = {
  trimBody,
  cloneEntry,
  nextAvailable,
  makeEntry,
  touchEntry,
};
