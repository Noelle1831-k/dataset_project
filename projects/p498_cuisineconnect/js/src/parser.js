// Line tokenizer and strict scalar parsers for the CuisineConnect engine.

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const tokens = [];
  let buf = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (buf.length > 0) {
        tokens.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf.length > 0) {
    tokens.push(buf);
  }
  return tokens;
}

function parse_int(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    throw new CommandError("SYNTAX");
  }
  let start = 0;
  let neg = false;
  if (tok[0] === "-" || tok[0] === "+") {
    neg = tok[0] === "-";
    start = 1;
  }
  if (start >= tok.length) {
    throw new CommandError("SYNTAX");
  }
  let value = 0;
  for (let i = start; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 48 || code > 57) {
      throw new CommandError("SYNTAX");
    }
    value = value * 10 + (code - 48);
  }
  return neg ? -value : value;
}

function parse_bounded(tok, low, high) {
  const value = parse_int(tok);
  if (value < low || value > high) {
    throw new CommandError("ARG");
  }
  return value;
}

function parse_arity(tokens, count) {
  if (tokens.length !== count) {
    throw new CommandError("SYNTAX");
  }
}

function parse_name(tok) {
  if (tok === undefined || tok.length === 0 || tok.length > 24) {
    throw new CommandError("ARG");
  }
  for (let i = 0; i < tok.length; i += 1) {
    const code = tok.charCodeAt(i);
    if (code < 33 || code > 126) {
      throw new CommandError("ARG");
    }
  }
  return tok;
}

function parse_enum(tok, allowed) {
  for (const item of allowed) {
    if (tok === item) {
      return tok;
    }
  }
  throw new CommandError("ARG");
}

function parse_pair(tok) {
  const parts = tok === undefined ? [] : tok.split(":");
  if (parts.length !== 2) {
    throw new CommandError("SYNTAX");
  }
  const dishId = parse_bounded(parts[0], 1, 99999);
  const qty = parse_bounded(parts[1], 1, 50);
  return [dishId, qty];
}

function parse_slot(tok) {
  const value = parse_int(tok);
  if (value === -1) {
    return value;
  }
  if (value < 0 || value > 1425) {
    throw new CommandError("ARG");
  }
  if (value % 15 !== 0) {
    throw new CommandError("ARG");
  }
  return value;
}

function parse_status_filter(tok) {
  if (tok === "ALL") {
    return tok;
  }
  return parse_enum(tok, ["NEW", "CUSTOMIZED", "SCHEDULED", "CANCELED"]);
}

module.exports = {
  CommandError,
  tokenize,
  parse_int,
  parse_bounded,
  parse_arity,
  parse_name,
  parse_enum,
  parse_pair,
  parse_slot,
  parse_status_filter,
};
