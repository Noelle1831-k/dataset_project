"""stdin-to-stdout command router for the collage layout engine."""

import sys

from lexer import ParseError, parse_line, require_exact
from metrics import render_report
from ops import OperationEngine
from search import render_photo, select_layers


def run(stdin):
    """Consume protocol lines, print canonical responses, and return status 0."""
    engine = OperationEngine()
    for raw in stdin:
        try:
            command, fields = parse_line(raw)
            if command is None:
                continue
            if command in ("EXIT", "QUIT"):
                if fields:
                    raise ParseError("SYNTAX")
                break
            if command in ("CREATE", "PLACE", "ADJUST", "STYLE", "ROLLBACK"):
                lines = engine.apply(command, fields)
                for line in lines:
                    print(line)
                continue
            if command == "FILTER":
                selected = select_layers(engine.registry.all_photos(), fields)
                print(f"OK FILTER matched={len(selected)}")
                for photo in selected:
                    print(render_photo(photo))
                continue
            if command == "REPORT":
                require_exact(fields, ("template",))
                template = engine.registry.get_template(fields["template"])
                photos = engine.registry.photos_for(template.id)
                print(render_report(template, photos))
                continue
            raise ParseError("SYNTAX")
        except ParseError as error:
            print(f"ERR {error.code}")
    return 0


def main():
    """Process standard input until EOF or an explicit termination command."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
