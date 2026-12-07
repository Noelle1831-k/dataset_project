"use strict";

const { classify } = require("./domain");

function normalize(text) {
  let compact = text.split(/\s+/).join("");
  for (const keyword of ["if", "for", "while", "switch", "return"]) {
    if (compact.startsWith(keyword + "(")) {
      compact = keyword + " " + compact.slice(keyword.length);
      break;
    }
  }
  return compact;
}

function formatSource(code, indentWidth) {
  const lines = [];
  let buffer = [];
  let depth = 0;
  let maxDepth = 0;

  function emit(text) {
    lines.push(" ".repeat(indentWidth * depth) + text);
  }

  function flush(suffix = "") {
    const text = normalize(buffer.join(""));
    buffer = [];
    if (text) emit(text + suffix);
    else if (suffix) emit(suffix);
  }

  for (const character of code) {
    if (character === "{") {
      const text = normalize(buffer.join(""));
      buffer = [];
      if (text === "else" && lines.length > 0 && lines[lines.length - 1].trim() === "}") {
        lines[lines.length - 1] += " else {";
      } else if (text) {
        emit(text + " {");
      } else {
        emit("{");
      }
      depth += 1;
      if (depth > maxDepth) maxDepth = depth;
    } else if (character === "}") {
      flush();
      depth = Math.max(0, depth - 1);
      emit("}");
    } else if (character === ";") {
      flush(";");
    } else {
      buffer.push(character);
    }
  }
  flush();

  const lineCount = lines.length;
  let score = 100 - 3 * (lineCount - 1) - 5 * maxDepth - Math.floor(code.length / 20);
  score = Math.max(0, Math.min(100, score));
  return { lines, depth: maxDepth, score };
}

function summarize(documents) {
  if (documents.length === 0) {
    return { count: 0, mean: 0, median: 0, max: 0, high: 0 };
  }
  const scores = documents.map((record) => record.score).sort((a, b) => a - b);
  const count = scores.length;
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? scores[middle]
    : Math.floor((scores[middle - 1] + scores[middle]) / 2);
  let total = 0;
  for (const score of scores) total += score;
  let high = 0;
  for (const score of scores) if (score >= 80) high += 1;
  return {
    count,
    mean: Math.floor(total / count),
    median,
    max: scores[count - 1],
    high,
  };
}

function renderFormat(record, rendered) {
  const output = [
    `OK FORMAT id=${record.ident} rev=${record.revision} score=${record.score} grade=${record.grade} lines=${record.lines} depth=${record.depth}`,
    `BEGIN ${record.ident}`,
  ];
  for (const line of rendered) output.push("| " + line);
  output.push("END " + record.ident);
  return output;
}

function renderLeaderboard(documents, stats) {
  const output = [
    `OK LEADERBOARD matched=${stats.count} shown=${documents.length} mean=${stats.mean} median=${stats.median} max=${stats.max} high=${stats.high}`,
  ];
  let rank = 1;
  for (const record of documents) {
    output.push(`# ${rank} id=${record.ident} lang=${record.lang} score=${record.score} grade=${record.grade} lines=${record.lines} depth=${record.depth}`);
    rank += 1;
  }
  return output;
}

module.exports = { normalize, formatSource, summarize, renderFormat, renderLeaderboard, classify };
