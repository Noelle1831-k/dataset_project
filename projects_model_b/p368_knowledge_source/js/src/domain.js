"use strict";

const MIN_PAGES = 1;
const MAX_PAGES = 100000;
const MAX_QUALITY = 1000;
const TEXT_RE = /^[A-Za-z0-9_-]{1,32}$/;
const FIELDS = ["title", "category", "pages", "quality"];

class DomainError extends Error {
  constructor(code = "DOMAIN") {
    super(code);
    this.code = code;
  }
}

function copySource(source) {
  return {
    id: source.id,
    title: source.title,
    category: source.category,
    pages: source.pages,
    quality: source.quality,
    spans: source.spans.map((span) => ({ start: span.start, end: span.end })),
  };
}

function checkText(value, label) {
  if (!TEXT_RE.test(value)) {
    throw new DomainError("ARG");
  }
  if (label === "category" && value.length > 16) {
    throw new DomainError("ARG");
  }
  return value;
}

function makeSource(id, title, category, pages, quality) {
  checkText(title, "title");
  checkText(category, "category");
  if (pages < MIN_PAGES || pages > MAX_PAGES || quality < 0 || quality > MAX_QUALITY) {
    throw new DomainError("DOMAIN");
  }
  return { id, title, category, pages, quality, spans: [] };
}

function applyUpdate(source, field, rawValue, decodeInt) {
  if (!FIELDS.includes(field)) {
    throw new DomainError("ARG");
  }
  if (field === "title" || field === "category") {
    source[field] = checkText(rawValue, field);
    return;
  }
  const low = field === "pages" ? MIN_PAGES : 0;
  const high = field === "pages" ? MAX_PAGES : MAX_QUALITY;
  const value = decodeInt(rawValue, low, high);
  if (field === "pages" && source.spans.length > 0) {
    const furthest = Math.max(...source.spans.map((span) => span.end));
    if (furthest > value) {
      throw new DomainError("DOMAIN");
    }
  }
  source[field] = value;
}

function mergeSpan(spans, start, end) {
  if (start < 0 || end > MAX_PAGES || start >= end) {
    throw new DomainError("DOMAIN");
  }
  let low = start;
  let high = end;
  const merged = [];
  const ordered = spans.slice().sort((a, b) => a.start - b.start || a.end - b.end);
  for (const span of ordered) {
    if (span.end < low || span.start > high) {
      merged.push({ start: span.start, end: span.end });
    } else {
      low = Math.min(low, span.start);
      high = Math.max(high, span.end);
    }
  }
  merged.push({ start: low, end: high });
  return merged.sort((a, b) => a.start - b.start || a.end - b.end);
}

function coveredUnits(spans) {
  let total = 0;
  for (const span of spans) {
    total += span.end - span.start;
  }
  return total;
}

function coverageBp(spans, pages) {
  if (pages <= 0) {
    return 0;
  }
  return Math.floor((coveredUnits(spans) * 10000) / pages);
}

module.exports = {
  MIN_PAGES, MAX_PAGES, MAX_QUALITY, FIELDS, DomainError,
  copySource, checkText, makeSource, applyUpdate, mergeSpan, coveredUnits, coverageBp,
};
