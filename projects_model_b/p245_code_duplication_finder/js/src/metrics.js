"use strict";

function percentileScaled(ordered, count) {
  let index = Math.floor((95 * count + 99) / 100) - 1;
  if (index < 0) index = 0;
  if (index > count - 1) index = count - 1;
  return ordered[index] * 100;
}

function summarize(files, blocks) {
  const lengths = blocks.map((block) => block.length);
  let totalTokens = 0;
  for (const file of files) totalTokens += file.ids.length;
  let dupTokens = 0;
  for (const length of lengths) dupTokens += length;
  let rate = totalTokens > 0 ? Math.floor(dupTokens * 10000 / totalTokens) : 0;
  rate = Math.min(rate, 10000);
  const count = lengths.length;
  let mean = 0;
  let median = 0;
  let p95 = 0;
  let maxlen = 0;
  if (count > 0) {
    const ordered = lengths.slice().sort((a, b) => a - b);
    mean = Math.floor(dupTokens * 100 / count);
    if (count % 2 === 1) {
      median = ordered[Math.floor(count / 2)] * 100;
    } else {
      median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) * 100 / 2);
    }
    p95 = percentileScaled(ordered, count);
    maxlen = ordered[count - 1];
  }
  const hit = new Set();
  for (const block of blocks) {
    hit.add(block.aName);
    hit.add(block.bName);
  }
  return [`OK METRICS files=${files.length} tokens=${totalTokens} blocks=${count} ` +
    `dup_tokens=${dupTokens} rate=${rate} mean=${mean} median=${median} ` +
    `p95=${p95} maxlen=${maxlen} files_hit=${hit.size}`];
}

module.exports = { summarize, percentileScaled };
