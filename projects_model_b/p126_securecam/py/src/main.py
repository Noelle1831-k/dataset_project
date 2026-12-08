"""SecureCam stdin-to-stdout command loop."""

import sys

from lexer import command_parts
from ops import OperationEngine

STOP_COMMANDS = ("EXIT", "QUIT")


class CliApp:
    """Thin protocol shell around the operation engine."""

    def __init__(self):
        self.engine = OperationEngine()

    def handle_line(self, line):
        """Execute one line and return False when the stream should stop."""
        command, args = command_parts(line)
        if command is None:
            return True
        if command in STOP_COMMANDS:
            return False
        lines, _ = self.engine.dispatch(command, args)
        for line in lines:
            print(line)
        return True

    def run(self):
        """Consume stdin until EOF or an explicit stop command."""
        for raw in sys.stdin:
            if not self.handle_line(raw):
                break
        return 0


def main():
    """Process entry point with deterministic exit status."""
    app = CliApp()
    return app.run()


if __name__ == "__main__":
    raise SystemExit(main())
