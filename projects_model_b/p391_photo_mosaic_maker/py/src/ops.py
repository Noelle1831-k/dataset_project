"""Stateful mosaic operations: registration, placement and undo."""
import lexer
from journal import JournalLog, undo_placements
from registry import Repository


class OperationEngine:
    """Applies mutating commands against the repository and journal."""

    def __init__(self, registry: Repository, journal: JournalLog):
        self.registry = registry
        self.journal = journal

    def register_tile(self, toks):
        if len(toks) != 6:
            return ["ERR SYNTAX"]
        tid = toks[1]
        if not lexer.is_ident(tid):
            return ["ERR ARG"]
        spec = lexer.decode_tile_args(toks[2:])
        if spec is None:
            return ["ERR ARG"]
        r, g, b, stock = spec
        self.registry.put_tile(tid, r, g, b, stock)
        return ["OK TILE tid=%s r=%d g=%d b=%d stock=%d"
                % (tid, r, g, b, stock)]

    def create_mosaic(self, toks):
        if len(toks) != 5:
            return ["ERR SYNTAX"]
        mid = toks[1]
        if not lexer.is_ident(mid):
            return ["ERR ARG"]
        grid = lexer.decode_grid_args(toks[2:4])
        if grid is None:
            return ["ERR ARG"]
        mode = lexer.decode_mode(toks[4])
        if mode is None:
            return ["ERR ARG"]
        if self.registry.mosaic(mid) is not None:
            return ["ERR EXISTS"]
        mosaic = self.registry.add_mosaic(mid, grid[0], grid[1], mode)
        return ["OK MOSAIC mid=%s cells=%d mode=%s"
                % (mid, mosaic.count(), toks[4])]

    def place_tile(self, toks):
        if len(toks) != 4:
            return ["ERR SYNTAX"]
        mid, cell_tok, tid = toks[1], toks[2], toks[3]
        if not lexer.is_ident(mid) or not lexer.is_ident(tid):
            return ["ERR ARG"]
        cell = lexer.decode_uint(cell_tok)
        if cell is None:
            return ["ERR ARG"]
        mosaic = self.registry.mosaic(mid)
        if mosaic is None:
            return ["ERR NO_MOSAIC"]
        if cell >= mosaic.count():
            return ["ERR NO_CELL"]
        tile = self.registry.tile(tid)
        if tile is None:
            return ["ERR NO_TILE"]
        if tile.stock <= 0:
            return ["ERR NO_STOCK"]
        prev = mosaic.cells[cell]
        if prev is not None:
            self.registry.tile(prev).stock += 1
        tile.stock -= 1
        mosaic.cells[cell] = tid
        self.journal.record(mid, cell, prev, tid)
        return ["OK PLACE mid=%s cell=%d tid=%s stock_left=%d"
                % (mid, cell, tid, tile.stock)]

    def clear_cell(self, toks):
        if len(toks) != 3:
            return ["ERR SYNTAX"]
        mid, cell_tok = toks[1], toks[2]
        if not lexer.is_ident(mid):
            return ["ERR ARG"]
        cell = lexer.decode_uint(cell_tok)
        if cell is None:
            return ["ERR ARG"]
        mosaic = self.registry.mosaic(mid)
        if mosaic is None:
            return ["ERR NO_MOSAIC"]
        if cell >= mosaic.count():
            return ["ERR NO_CELL"]
        prev = mosaic.cells[cell]
        if prev is None:
            return ["ERR EMPTY"]
        self.registry.tile(prev).stock += 1
        mosaic.cells[cell] = None
        self.journal.record(mid, cell, prev, None)
        return ["OK CLEAR mid=%s cell=%d" % (mid, cell)]

    def rollback(self, toks):
        if len(toks) != 3:
            return ["ERR SYNTAX"]
        mid = toks[1]
        if not lexer.is_ident(mid):
            return ["ERR ARG"]
        k = lexer.decode_rollback(toks[1:])
        if k is None:
            return ["ERR ARG"]
        mosaic = self.registry.mosaic(mid)
        if mosaic is None:
            return ["ERR NO_MOSAIC"]
        if self.journal.depth(mid) == 0:
            return ["ERR EMPTY"]
        reverted = undo_placements(self.journal, self.registry, mid, k)
        return ["OK ROLLBACK mid=%s reverted=%d filled=%d"
                % (mid, reverted, self.registry.filled_count(mosaic))]
