"use strict";

const { parseInteger, parseLang } = require("./parser");
const { selectNotes, idOrder } = require("./query");

function validateTop(parts) {
  if (parts.length !== 3) {
    return [null, "ARGS"];
  }
  const limitResult = parseInteger(parts[1], 1, 100);
  const langResult = parseLang(parts[2], true);
  if (limitResult[1] || langResult[1]) {
    return [null, "VALUE"];
  }
  return [{ limit: limitResult[0], lang: langResult[0] }, null];
}

function rankNotes(notes, limit) {
  const ordered = notes.slice();
  ordered.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.lines !== right.lines) {
      return right.lines - left.lines;
    }
    return idOrder(left, right);
  });
  return ordered.slice(0, limit);
}

function renderTop(store, parts) {
  const validation = validateTop(parts);
  if (validation[1]) {
    return `ERR ${validation[1]}`;
  }
  const { limit, lang } = validation[0];
  const candidates = selectNotes(store, lang, "*", 0, 100);
  const chosen = rankNotes(candidates, limit);
  const lines = [`TOP ${limit}`];
  for (let i = 0; i < chosen.length; i += 1) {
    const note = chosen[i];
    lines.push(`RANK ${i + 1} ${note.id} ${note.score} ${note.lines}`);
  }
  lines.push(`END ${chosen.length}`);
  return lines.join("\n");
}

module.exports = { validateTop, rankNotes, renderTop };
