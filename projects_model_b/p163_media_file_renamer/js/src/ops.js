"use strict";
// Stateful catalog operations, rename planning and rollback adaptation.
const lexer = require("./lexer");
const domain = require("./domain");

function shape(fields, required, optional) {
  const extras = optional || [];
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      return "ARG";
    }
  }
  for (const key of Object.keys(fields)) {
    if (!required.includes(key) && !extras.includes(key)) {
      return "ARG";
    }
  }
  return null;
}

function validComponent(text, limit) {
  return text.length > 0 && text.length <= limit && lexer.charsOk(text, domain.FILE_CHARS);
}

function validTemplate(text) {
  if (!text || text.length > 40) {
    return false;
  }
  let index = 0;
  while (index < text.length) {
    if (text[index] === "{") {
      const close = text.indexOf("}", index + 1);
      const key = close < 0 ? "" : text.slice(index + 1, close);
      if (close < 0 || !["id", "kind", "idx"].includes(key)) {
        return false;
      }
      index = close + 1;
    } else if (text[index] === "}" || !lexer.charsOk(text[index], domain.FILE_CHARS)) {
      return false;
    } else {
      index += 1;
    }
  }
  return true;
}

function renderTemplate(template, record, index) {
  const parts = [];
  let pos = 0;
  while (pos < template.length) {
    if (template[pos] !== "{") {
      parts.push(template[pos]);
      pos += 1;
      continue;
    }
    const close = template.indexOf("}", pos + 1);
    const key = template.slice(pos + 1, close);
    if (key === "id") {
      parts.push(record.fid);
    } else if (key === "kind") {
      parts.push(record.kind);
    } else {
      parts.push(String(index));
    }
    pos = close + 1;
  }
  return parts.join("");
}

function createOperations(registry, journal) {
  function register(fields) {
    let code = shape(fields, ["id", "name", "kind", "size", "folder"]);
    if (code) return { lines: [], error: code };
    const parsedId = lexer.parseId(fields.id);
    if (parsedId.error) return { lines: [], error: parsedId.error };
    const parsedSize = lexer.parseSize(fields.size);
    if (parsedSize.error) return { lines: [], error: parsedSize.error };
    const built = domain.buildRecord(parsedId.value, fields.name, fields.kind,
      parsedSize.value, fields.folder);
    if (built.error) return { lines: [], error: built.error };
    if (!registry.add(built.record)) return { lines: [], error: "EXISTS" };
    journal.record([{ fid: parsedId.value, before: null }]);
    return { lines: [`OK REGISTER id=${parsedId.value} total=${registry.count()}`], error: null };
  }

  function update(fields) {
    let code = shape(fields, ["id", "field", "value"]);
    if (code) return { lines: [], error: code };
    const parsedId = lexer.parseId(fields.id);
    if (parsedId.error) return { lines: [], error: parsedId.error };
    const record = registry.get(parsedId.value);
    if (!record) return { lines: [], error: "NOTFOUND" };
    if (!domain.FIELDS.includes(fields.field)) return { lines: [], error: "ARG" };
    const decoded = domain.decodeField(fields.field, fields.value);
    if (decoded.error) return { lines: [], error: decoded.error };
    if (fields.field === "name" && registry.nameUsed(decoded.value, parsedId.value)) {
      return { lines: [], error: "EXISTS" };
    }
    const before = domain.cloneRecord(record);
    domain.assignField(record, fields.field, decoded.value);
    journal.record([{ fid: parsedId.value, before }]);
    return {
      lines: [`OK UPDATE id=${parsedId.value} field=${fields.field} value=${decoded.value}`],
      error: null
    };
  }

  function remove(fields) {
    let code = shape(fields, ["id"]);
    if (code) return { lines: [], error: code };
    const parsedId = lexer.parseId(fields.id);
    if (parsedId.error) return { lines: [], error: parsedId.error };
    const record = registry.remove(parsedId.value);
    if (!record) return { lines: [], error: "NOTFOUND" };
    journal.record([{ fid: parsedId.value, before: record }]);
    return { lines: [`OK REMOVE id=${parsedId.value} total=${registry.count()}`], error: null };
  }

  function rename(fields) {
    let code = shape(fields, ["mode", "value"], ["kind", "folder", "dest", "dry"]);
    if (code) return { lines: [], error: code };
    const mode = fields.mode;
    const value = fields.value;
    if (!["prefix", "suffix", "template"].includes(mode)) return { lines: [], error: "VALUE" };
    if (mode === "template") {
      if (!validTemplate(value)) return { lines: [], error: "VALUE" };
    } else if (!validComponent(value, 20)) {
      return { lines: [], error: "VALUE" };
    }
    let kind = fields.kind === undefined ? "all" : fields.kind;
    if (kind !== "all") {
      const parsed = lexer.parseEnum(kind, lexer.KINDS);
      if (parsed.error) return { lines: [], error: parsed.error };
      kind = parsed.value;
    }
    let folder = fields.folder === undefined ? "all" : fields.folder;
    if (folder !== "all") {
      const parsed = lexer.parseFolder(folder);
      if (parsed.error) return { lines: [], error: parsed.error };
      folder = parsed.value;
    }
    let dest = null;
    if (Object.prototype.hasOwnProperty.call(fields, "dest")) {
      const parsed = lexer.parseFolder(fields.dest);
      if (parsed.error) return { lines: [], error: parsed.error };
      dest = parsed.value;
    }
    let dry = 0;
    if (Object.prototype.hasOwnProperty.call(fields, "dry")) {
      const parsed = lexer.parseNumberToken(fields.dry, 0, 1);
      if (parsed.error) return { lines: [], error: parsed.error };
      dry = parsed.value;
    }
    const matches = registry.records().filter((record) =>
      (kind === "all" || record.kind === kind) &&
      (folder === "all" || record.folder === folder));
    const used = new Set(registry.allRecords()
      .filter((record) => !matches.includes(record))
      .map((record) => record.name));
    const plan = [];
    for (let index = 0; index < matches.length; index += 1) {
      const record = matches[index];
      const parts = domain.splitName(record.name);
      if (parts.stem === null) return { lines: [], error: "VALUE" };
      let base = parts.stem;
      if (mode === "prefix") {
        base = value + parts.stem;
      } else if (mode === "suffix") {
        base = parts.stem + value;
      } else {
        base = renderTemplate(value, record, index + 1);
      }
      if (!base || base.length > 55) return { lines: [], error: "VALUE" };
      let candidate = base;
      let serial = 1;
      let newName = `${candidate}.${parts.ext}`;
      while (used.has(newName)) {
        serial += 1;
        candidate = `${base}_${serial}`;
        newName = `${candidate}.${parts.ext}`;
      }
      if (newName.length > 60 || !domain.validName(newName)) {
        return { lines: [], error: "VALUE" };
      }
      used.add(newName);
      plan.push({ record, oldName: record.name, newName });
    }
    const lines = plan.map((entry) =>
      `RENAME id=${entry.record.fid} old=${entry.oldName} new=${entry.newName}`);
    if (dry === 0 && plan.length > 0) {
      const snapshots = [];
      for (const entry of plan) {
        snapshots.push({ fid: entry.record.fid, before: domain.cloneRecord(entry.record) });
        entry.record.name = entry.newName;
        if (dest !== null) entry.record.folder = dest;
      }
      journal.record(snapshots);
    }
    lines.push(`OK RENAME dry=${dry} changed=${plan.length}`);
    return { lines, error: null };
  }

  function rollback(fields) {
    let code = shape(fields, [], ["steps"]);
    if (code) return { lines: [], error: code };
    let steps = 1;
    if (Object.prototype.hasOwnProperty.call(fields, "steps")) {
      const parsed = lexer.parseNumberToken(fields.steps, 1, 1000);
      if (parsed.error) return { lines: [], error: parsed.error };
      steps = parsed.value;
    }
    if (journal.count() === 0) return { lines: [], error: "EMPTY" };
    const actual = journal.rollback(steps, registry);
    return {
      lines: [`OK ROLLBACK steps=${actual} remaining=${journal.count()}`],
      error: null
    };
  }

  return { register, update, remove, rename, rollback };
}

module.exports = { shape, validComponent, validTemplate, renderTemplate, createOperations };
