"use strict";

const P = require("./parser");
const R = require("./ranking");

function totalArea(frames) {
  let total = 0;
  for (let i = 0; i < frames.length; i += 1) {
    total += frames[i].area();
  }
  return total;
}

function meanArea(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianArea(frames) {
  if (frames.length === 0) {
    return 0;
  }
  const ordered = R.sortFrames(frames, "area");
  const pick = Math.floor((ordered.length - 1) / 2);
  return ordered[pick].area();
}

function maxBorder(frames) {
  let best = 0;
  for (let i = 0; i < frames.length; i += 1) {
    if (frames[i].border > best) {
      best = frames[i].border;
    }
  }
  return best;
}

function coveredBp(st, frames) {
  const cap = st.capacity();
  if (cap <= 0) {
    return 0;
  }
  const bp = Math.floor((totalArea(frames) * 10000) / cap);
  if (bp > 10000) {
    return 10000;
  }
  return bp;
}

function styleBreakdown(frames) {
  if (frames.length === 0) {
    return "-";
  }
  const parts = [];
  for (let i = 0; i < P.STYLES.length; i += 1) {
    const style = P.STYLES[i];
    let seen = 0;
    for (let j = 0; j < frames.length; j += 1) {
      if (frames[j].style === style) {
        seen += 1;
      }
    }
    if (seen > 0) {
      parts.push(style + ":" + seen);
    }
  }
  return parts.join(",");
}

function cmdStats(st) {
  if (!st.hasCanvas) {
    return { line: "ERR NO_CANVAS", ok: false };
  }
  const frames = st.frames;
  const count = frames.length;
  const total = totalArea(frames);
  const mean = meanArea(total, count);
  const median = medianArea(frames);
  const border = maxBorder(frames);
  const bp = coveredBp(st, frames);
  const styles = styleBreakdown(frames);
  const line = "OK STATS " + count + " " + total + " " + bp + " " + mean + " " +
    median + " " + border + " " + styles;
  return { line, ok: true };
}

function reportLine(st) {
  const total = totalArea(st.frames);
  return "REPORT " + st.frames.length + " " + total + " " + coveredBp(st, st.frames);
}

module.exports = {
  totalArea,
  meanArea,
  medianArea,
  maxBorder,
  coveredBp,
  styleBreakdown,
  cmdStats,
  reportLine,
};
