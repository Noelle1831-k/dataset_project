"use strict";

const { renderTitle } = require("./parser");

const KEYWORDS = {
  py: "def return import for in if else elif while class None True False not with".split(" "),
  js: "const let var function return if else for while class new typeof null true false".split(" "),
  cpp: "int return if else for while class struct const void using namespace std true false auto".split(" "),
  c: "int return if else for while struct const void char unsigned long static true false".split(" "),
  go: "func return if else for range var const type struct package import map true false".split(" "),
  rs: "fn let mut return if else for while struct impl match use pub true false".split(" "),
  java: "public private static void class int return if else for while new true false".split(" "),
  sh: "if then else fi for do done echo exit while".split(" "),
};

const COMMENT = {
  py: "#", sh: "#", js: "//", cpp: "//", c: "//", go: "//", rs: "//", java: "//",
};

function listRows(store, lang) {
  const result = [];
  const ids = store.ids().sort();
  for (const id of ids) {
    const snippet = store.get(id);
    if (lang !== "*" && snippet.lang !== lang) {
      continue;
    }
    const tagText = snippet.tags.length > 0 ? snippet.tags.join(",") : "-";
    result.push([id, snippet.lang, snippet.lineCount(), tagText, renderTitle(snippet.title)]);
  }
  return result;
}

function matches(snippet, needle) {
  if (renderTitle(snippet.title).toLowerCase().indexOf(needle) >= 0) {
    return true;
  }
  for (const tag of snippet.tags) {
    if (tag.indexOf(needle) >= 0) {
      return true;
    }
  }
  for (const line of snippet.body) {
    if (line.toLowerCase().indexOf(needle) >= 0) {
      return true;
    }
  }
  return false;
}

function searchRows(store, term) {
  const needle = term.toLowerCase();
  const result = [];
  for (const id of store.ids().sort()) {
    const snippet = store.get(id);
    if (matches(snippet, needle)) {
      result.push([id, snippet.lang, renderTitle(snippet.title)]);
    }
  }
  return result;
}

function expandTabs(line) {
  const out = [];
  let col = 0;
  for (const ch of line) {
    if (ch === "\t") {
      const pad = 4 - (col % 4);
      out.push(" ".repeat(pad));
      col += pad;
    } else {
      out.push(ch);
      col += 1;
    }
  }
  return out.join("");
}

function wrapLine(line, width) {
  if (width <= 0 || line.length <= width) {
    return [line];
  }
  const trimmed = line.replace(/^ +/, "");
  const lead = line.length - trimmed.length;
  let pad = "";
  for (let i = 0; i < lead + 4; i += 1) {
    pad += " ";
  }
  const chunks = [];
  let rest = line;
  while (rest.length > width) {
    let cut = rest.lastIndexOf(" ", width);
    if (cut < 1) {
      cut = width;
    }
    const head = rest.slice(0, cut).replace(/[ \t]+$/, "");
    const tail = rest.slice(cut).replace(/^\s+/, "");
    if (!tail) {
      if (head) {
        chunks.push(head);
      }
      rest = "";
      break;
    }
    if (!head) {
      rest = tail;
      continue;
    }
    chunks.push(head);
    rest = pad + tail;
  }
  if (rest.trim()) {
    chunks.push(rest.replace(/[ \t]+$/, ""));
  }
  return chunks;
}

function highlight(line, lang) {
  const marks = KEYWORDS[lang] || [];
  const comment = COMMENT[lang] || "#";
  const out = [];
  let i = 0;
  const n = line.length;
  while (i < n) {
    const ch = line.charAt(i);
    if (comment === "#" && ch === "#") {
      out.push("{#" + line.slice(i) + "#}");
      break;
    }
    if (comment === "//" && ch === "/" && line.charAt(i + 1) === "/") {
      out.push("{#" + line.slice(i) + "#}");
      break;
    }
    if (ch === '"' || ch === "'") {
      let j = line.indexOf(ch, i + 1);
      if (j < 0) {
        j = n - 1;
      }
      out.push("<<" + line.slice(i, j + 1) + ">>");
      i = j + 1;
      continue;
    }
    if (/[0-9]/.test(ch)) {
      let j = i;
      while (j < n && (/[0-9]/.test(line.charAt(j)) || line.charAt(j) === ".")) {
        j += 1;
      }
      out.push("((" + line.slice(i, j) + "))");
      i = j;
      continue;
    }
    if (/[A-Za-z_]/.test(ch)) {
      let j = i;
      while (j < n && /[A-Za-z0-9_]/.test(line.charAt(j))) {
        j += 1;
      }
      const word = line.slice(i, j);
      if (marks.indexOf(word) >= 0) {
        out.push("[[" + word + "]]");
      } else {
        out.push(word);
      }
      i = j;
      continue;
    }
    out.push(ch);
    i += 1;
  }
  return out.join("");
}

function formatBody(snippet, width, mode) {
  const out = [];
  let blankRun = 0;
  for (const raw of snippet.body) {
    const line = expandTabs(raw).replace(/[ \t]+$/, "");
    if (!line) {
      blankRun += 1;
      if (blankRun > 1) {
        continue;
      }
    } else {
      blankRun = 0;
    }
    for (const chunk of wrapLine(line, width)) {
      out.push(chunk);
    }
  }
  while (out.length > 0 && !out[out.length - 1].trim()) {
    out.pop();
  }
  if (mode === "hl") {
    return out.map((line) => highlight(line, snippet.lang));
  }
  return out;
}

module.exports = {
  listRows: listRows,
  searchRows: searchRows,
  expandTabs: expandTabs,
  wrapLine: wrapLine,
  highlight: highlight,
  formatBody: formatBody,
};
