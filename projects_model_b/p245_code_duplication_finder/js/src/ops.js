"use strict";

const {
  DEFAULT_MIN_BLOCK, MAX_BLOCK_RECORDS, MAX_FILES, MAX_HISTORY,
  MAX_MIN_BLOCK, MAX_TOKENS, MIN_BLOCK, makeSourceFile,
} = require("./domain");
const {
  fail, readPairs, parseIntBounded, parseName, parseOptional, parseTokens,
} = require("./lexer");
const { detectBlocks, filterBlocks, topBlocks } = require("./search");
const { summarize } = require("./metrics");

function createEngine(repo, journal) {
  let blocks = [];
  let scanMin = 0;
  let truncated = false;

  function invalidate() {
    blocks = [];
    scanMin = 0;
    truncated = false;
  }

  function tokenIds(raw) {
    const words = parseTokens(raw, MAX_TOKENS);
    const ids = words.map((word) => repo.intern(word));
    if (ids.some((ident) => ident < 0)) fail("ERR RANGE");
    return ids;
  }

  function handleRegister(args) {
    const fields = readPairs(args, ["file", "tokens"], ["file", "tokens"]);
    const name = parseName(fields.file);
    if (repo.has(name)) fail("ERR DUPLICATE");
    if (repo.size() >= MAX_FILES) fail("ERR RANGE");
    const ids = tokenIds(fields.tokens);
    journal.record("REGISTER", name, []);
    repo.add(makeSourceFile(name, ids));
    invalidate();
    return [`OK REGISTER file=${name} tokens=${ids.length}`];
  }

  function handleUpdate(args) {
    const fields = readPairs(args, ["file", "tokens"], ["file", "tokens"]);
    const name = parseName(fields.file);
    const entry = repo.get(name);
    if (!entry) fail("ERR NOT_FOUND");
    const ids = tokenIds(fields.tokens);
    journal.record("UPDATE", name, entry.tokenIds);
    repo.setTokens(name, ids);
    invalidate();
    return [`OK UPDATE file=${name} tokens=${ids.length}`];
  }

  function handleRemove(args) {
    const fields = readPairs(args, ["file"], ["file"]);
    const name = parseName(fields.file);
    const entry = repo.get(name);
    if (!entry) fail("ERR NOT_FOUND");
    journal.record("REMOVE", name, entry.tokenIds);
    repo.drop(name);
    invalidate();
    return [`OK REMOVE file=${name}`];
  }

  function handleScan(args) {
    const fields = readPairs(args, ["minlen"], []);
    const size = parseOptional(fields, "minlen", DEFAULT_MIN_BLOCK, MIN_BLOCK,
      MAX_MIN_BLOCK);
    const files = repo.filesInOrder();
    const result = detectBlocks(files, size, MAX_BLOCK_RECORDS, repo.wordAt);
    blocks = result.blocks;
    truncated = result.truncated;
    scanMin = size;
    const pairs = files.length * (files.length - 1) / 2;
    return [`OK SCAN files=${files.length} pairs=${pairs} ` +
      `blocks=${blocks.length} truncated=${truncated ? 1 : 0}`];
  }

  function handleFilter(args) {
    if (scanMin === 0) fail("ERR NO_SCAN");
    const fields = readPairs(args, ["file", "minlen"], ["file"]);
    const name = parseName(fields.file);
    if (!repo.has(name)) fail("ERR NOT_FOUND");
    const size = parseOptional(fields, "minlen", scanMin, MIN_BLOCK, MAX_MIN_BLOCK);
    const chosen = filterBlocks(blocks, name, size);
    const lines = [`OK FILTER file=${name} minlen=${size} blocks=${chosen.length}`];
    for (const block of chosen) lines.push(block.render());
    return lines;
  }

  function handleReport(args) {
    if (scanMin === 0) fail("ERR NO_SCAN");
    const fields = readPairs(args, ["top"], []);
    const top = parseOptional(fields, "top", 5, 1, 50);
    const chosen = topBlocks(blocks, top);
    const lines = [`OK REPORT top=${top} blocks=${chosen.length} total=${blocks.length}`];
    for (const block of chosen) lines.push(block.render());
    return lines;
  }

  function handleRollback(args) {
    const fields = readPairs(args, ["n"], ["n"]);
    if (journal.depth() === 0) fail("ERR EMPTY");
    const count = parseIntBounded(fields.n, 1, MAX_HISTORY);
    if (count > journal.depth()) fail("ERR RANGE");
    const remaining = journal.rollback(count, repo);
    invalidate();
    return [`OK ROLLBACK reverted=${count} remaining=${remaining} ` +
      `files=${repo.size()}`];
  }

  function handleMetrics(args) {
    readPairs(args, [], []);
    if (scanMin === 0) fail("ERR NO_SCAN");
    return summarize(repo.filesInOrder(), blocks);
  }

  return {
    handleRegister, handleUpdate, handleRemove, handleScan, handleFilter,
    handleReport, handleRollback, handleMetrics,
  };
}

module.exports = { createEngine };
