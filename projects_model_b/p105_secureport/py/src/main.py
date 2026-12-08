"""SecurePort stdin/stdout line-protocol entry point."""
import sys

from journal import JournalLog
from lexer import LexError, normalize, tokenize
from ops import OperationEngine
from registry import Repository

EXIT_WORDS = ("EXIT", "QUIT")


def process(raw_input):
    """Process a full stdin transcript and return newline-terminated output."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    output = []
    for line in raw_input:
        try:
            tokens = tokenize(line)
        except LexError:
            output.append("ERR SYNTAX")
            continue
        if not tokens:
            continue
        command = normalize(tokens[0])
        if command in EXIT_WORDS:
            break
        try:
            _ok, lines = engine.handle(command, tokens[1:])
        except Exception:
            lines = ["ERR SYNTAX"]
        output.extend(lines)
    return "\n".join(output) + ("\n" if output else "")


def main():
    """Consume standard input and write deterministic protocol output."""
    sys.stdout.write(process(sys.stdin.read().splitlines()))


if __name__ == "__main__":
    main()
