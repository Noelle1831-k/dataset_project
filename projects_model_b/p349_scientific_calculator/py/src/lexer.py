"""Line and expression tokenization with strict integer decoding."""
from dataclasses import dataclass

MAX_INPUT = 10 ** 12


class LexError(Exception):
    """Raised when a token or integer literal is malformed."""


@dataclass(frozen=True)
class Token:
    kind: str
    text: str


def split_line(line):
    """Split a command line on whitespace after trimming it."""
    return line.strip().split()


def parse_int(text):
    """Decode a bounded base-10 integer or raise LexError."""
    if text is None or text == "":
        raise LexError("empty integer")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise LexError("bad integer")
    if len(body) > 15:
        raise LexError("integer overflow")
    value = int(text)
    if abs(value) > MAX_INPUT:
        raise LexError("integer overflow")
    return value


def is_identifier(text):
    """Accept short ASCII names beginning with a letter."""
    if not text or len(text) > 24 or not text[0].isalpha():
        return False
    return all(ch.isalnum() or ch == "_" for ch in text)


def tokenize(expr):
    """Tokenize an arithmetic expression into typed tokens."""
    tokens = []
    i = 0
    while i < len(expr):
        ch = expr[i]
        if ch.isspace():
            i += 1
            continue
        if ch.isdigit():
            start = i
            while i < len(expr) and expr[i].isdigit():
                i += 1
            tokens.append(Token("NUM", expr[start:i]))
            continue
        if ch.isalpha() or ch == "_":
            start = i
            while i < len(expr) and (expr[i].isalnum() or expr[i] == "_"):
                i += 1
            tokens.append(Token("IDENT", expr[start:i]))
            continue
        if ch in "+-*/%^":
            tokens.append(Token("OP", ch))
        elif ch == "(":
            tokens.append(Token("LP", ch))
        elif ch == ")":
            tokens.append(Token("RP", ch))
        elif ch == ",":
            tokens.append(Token("COMMA", ch))
        else:
            raise LexError("unknown character")
        i += 1
    tokens.append(Token("EOF", ""))
    return tokens


def normalized(tokens):
    """Render tokens as a whitespace-free canonical expression."""
    return "".join(tok.text for tok in tokens if tok.kind != "EOF")
