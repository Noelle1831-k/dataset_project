"""Deterministic line tokenizer plus strict typed decoders."""
import re

MAX_ABS_INT = 10 ** 15
MAX_WORD_LEN = 24
MAX_CMD_LEN = 12
_WORD = re.compile(r"[A-Za-z][A-Za-z0-9_]*\Z")
_INT = re.compile(r"-?[0-9]+\Z")
_SPACES = re.compile(r"[ \t]+")


class TokenError(ValueError):
    """Syntax-level failure raised while decoding a protocol line."""

    def __init__(self, detail, code="BAD_SYNTAX"):
        super().__init__(detail)
        self.detail = detail
        self.code = code


def tokenize(line):
    """Split one physical line into whitespace separated tokens."""
    stripped = line.strip()
    if stripped == "":
        return []
    return _SPACES.split(stripped)


def decode_word(token, limit=MAX_WORD_LEN):
    """Decode an identifier token; reject odd lengths and characters."""
    if token is None or len(token) > limit or not _WORD.match(token):
        raise TokenError("word")
    return token


def decode_command(token):
    """Decode a command mnemonic and normalise it to upper case."""
    return decode_word(token, MAX_CMD_LEN).upper()


def decode_int(token):
    """Strict base-10 decode with an explicit shared magnitude bound."""
    if token is None or not _INT.match(token):
        raise TokenError("int")
    value = int(token)
    if value > MAX_ABS_INT or value < -MAX_ABS_INT:
        raise TokenError("magnitude")
    return value


def decode_int_in(token, low, high):
    """Decode an integer and enforce an inclusive domain interval."""
    value = decode_int(token)
    if value < low or value > high:
        raise TokenError("bounds", "BAD_ARG")
    return value


def expect_arity(tokens, low, high=None):
    """Validate the token count, allowing an optional trailing argument."""
    ceiling = low if high is None else high
    if len(tokens) < low or len(tokens) > ceiling:
        raise TokenError("arity")
    return tokens
