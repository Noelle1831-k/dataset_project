"use strict";

function eligible(store, minSev) {
  const rows = [];
  for (const vid of store.vulnIds()) {
    const vuln = store.vuln(vid);
    if (vuln.severity >= minSev) {
      rows.push(vuln);
    }
  }
  return rows;
}

function openFindings(store) {
  const rows = [];
  for (const vid of store.vulnIds()) {
    const vuln = store.vuln(vid);
    if (vuln.patched === 0) {
      rows.push(vuln);
    }
  }
  return rows;
}

function assetFindings(store, aid, onlyOpen) {
  const rows = [];
  for (const vid of store.vulnIds()) {
    const vuln = store.vuln(vid);
    if (vuln.aid !== aid) {
      continue;
    }
    if (onlyOpen && vuln.patched === 1) {
      continue;
    }
    rows.push(vuln);
  }
  return rows;
}

function listFindings(store, minSev) {
  const rows = eligible(store, minSev);
  const lines = [];
  for (const vuln of rows) {
    const text =
      `VULN ${vuln.vid} ${vuln.aid} ${vuln.severity} ` +
      `${vuln.scoreBp} ${vuln.patched}`;
    lines.push(text);
  }
  lines.push(`END ${rows.length}`);
  return lines;
}

module.exports = { eligible, openFindings, assetFindings, listFindings };
