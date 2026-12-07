"use strict";

const parser = require("./parser");

function format_req(row) {
  return "REQ " + row.id + " " + row.emp + " " + row.days + " " + row.start +
    " " + row.kind + " " + row.status + " " + row.priority;
}

function matches_filter(row, wanted_status, wanted_kind) {
  if (wanted_status !== null && row.status !== wanted_status) {
    return false;
  }
  if (wanted_kind !== null && row.kind !== wanted_kind) {
    return false;
  }
  return true;
}

function collect_rows(store, wanted_status, wanted_kind) {
  const rows = [];
  for (let i = 0; i < store.requests.length; i += 1) {
    const row = store.requests[i];
    if (matches_filter(row, wanted_status, wanted_kind)) {
      rows.push(row);
    }
  }
  return rows;
}

function ledger_view(store, emp) {
  const ledger = store.find_emp(emp);
  if (ledger === null) {
    return null;
  }
  let used = ledger.used;
  if (used < 0) {
    used = 0;
  }
  let available = ledger.limit - used;
  if (available < 0) {
    available = 0;
  }
  return { limit: ledger.limit, used: used, available: available };
}

function cmd_get(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  return [format_req(row)];
}

function cmd_list(store, tokens) {
  if (tokens.length > 3) {
    return ["ERR SYNTAX"];
  }
  let wanted_status = null;
  let wanted_kind = null;
  if (tokens.length >= 2) {
    wanted_status = parser.parse_filter(tokens[1], parser.STATUSES);
    if (wanted_status === false) {
      return ["ERR ARG"];
    }
  }
  if (tokens.length === 3) {
    wanted_kind = parser.parse_filter(tokens[2], parser.KINDS);
    if (wanted_kind === false) {
      return ["ERR ARG"];
    }
  }
  const rows = collect_rows(store, wanted_status, wanted_kind);
  const lines = ["LIST " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(format_req(rows[i]));
  }
  return lines;
}

function cmd_status(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const rid = parser.parse_int(tokens[1], 1, 999999);
  if (rid === null) {
    return ["ERR ARG"];
  }
  const row = store.find_req(rid);
  if (row === null) {
    return ["ERR NOTFOUND"];
  }
  const view = ledger_view(store, row.emp);
  const used = view !== null ? view.used : 0;
  const avail = view !== null ? view.available : 0;
  return ["STATUS " + rid + " " + row.status + " " + row.emp + " " + used + " " + avail];
}

function cmd_balance(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const emp = tokens[1];
  if (!parser.valid_emp(emp)) {
    return ["ERR ARG"];
  }
  const view = ledger_view(store, emp);
  if (view === null) {
    return ["ERR NOTFOUND"];
  }
  return ["BALANCE " + emp + " " + view.limit + " " + view.used + " " + view.available];
}

module.exports = { format_req, matches_filter, collect_rows, ledger_view,
  cmd_get, cmd_list, cmd_status, cmd_balance };
