"""Stateful password policy operations and deterministic generation."""

import domain
import journal
import lexer


CREATE_KEYS = {"id", "len", "upper", "lower", "digits", "symbols",
               "ambiguous", "seed"}
UPDATE_KEYS = {"id", "len", "upper", "lower", "digits", "symbols",
               "ambiguous", "seed"}
FLAG_NAMES = ("upper", "lower", "digits", "symbols")


class OperationEngine:
    """Apply validated commands to a registry while recording rollback data."""

    def __init__(self, registry, log):
        self.registry = registry
        self.log = log

    def _commit(self, kind, recipe, before):
        self.registry.put(recipe)
        revision = self.registry.revision + 1
        self.log.record(kind, recipe.rid, before, self.registry.revision)
        self.registry.revision = revision
        return revision

    def create(self, values):
        lexer.reject_unknown(values, CREATE_KEYS)
        recipe = domain.build_recipe(values)
        if self.registry.exists(recipe.rid):
            raise lexer.LexError("E_DUPLICATE", "id already exists")
        revision = self._commit("create", recipe, None)
        return ["OK CREATE id=%s rev=%d" % (recipe.rid, revision)]

    def update(self, values):
        lexer.reject_unknown(values, UPDATE_KEYS)
        rid = lexer.parse_id(values, "id", required=True)
        current = self.registry.get(rid)
        if current is None:
            raise lexer.LexError("E_NOT_FOUND", "unknown id")
        changed = [key for key in UPDATE_KEYS if key != "id" and key in values]
        if not changed:
            raise lexer.LexError("E_ARG", "update needs a policy field")
        before = domain.clone_recipe(current)
        length = lexer.parse_int(values, "len", 4, 128, current.length)
        upper = lexer.parse_bool(values, "upper", False, current.upper)
        lower = lexer.parse_bool(values, "lower", False, current.lower)
        digits = lexer.parse_bool(values, "digits", False, current.digits)
        symbols = lexer.parse_bool(values, "symbols", False, current.symbols)
        ambiguous = lexer.parse_bool(values, "ambiguous", False,
                                     current.ambiguous)
        seed = lexer.parse_int(values, "seed", 1, 2147483647, current.seed)
        domain.validate_policy(length, upper, lower, digits, symbols)
        current.length = length
        current.upper = upper
        current.lower = lower
        current.digits = digits
        current.symbols = symbols
        current.ambiguous = ambiguous
        current.seed = seed
        domain.invalidate(current)
        revision = self._commit("update", current, before)
        return ["OK UPDATE id=%s rev=%d version=%d" %
                (rid, revision, current.version)]

    def remove(self, values):
        lexer.reject_unknown(values, {"id"})
        rid = lexer.parse_id(values, "id", required=True)
        current = self.registry.get(rid)
        if current is None:
            raise lexer.LexError("E_NOT_FOUND", "unknown id")
        before = domain.clone_recipe(current)
        self.registry.delete(rid)
        revision = self.registry.revision + 1
        self.log.record("remove", rid, before, self.registry.revision)
        self.registry.revision = revision
        return ["OK REMOVE id=%s rev=%d" % (rid, revision)]

    def generate(self, values):
        lexer.reject_unknown(values, {"id"})
        rid = lexer.parse_id(values, "id", required=True)
        recipe = self.registry.get(rid)
        if recipe is None:
            raise lexer.LexError("E_NOT_FOUND", "unknown id")
        before = domain.clone_recipe(recipe)
        recipe.password = self._materialize(recipe)
        recipe.generated = True
        recipe.entropy = recipe.length * max(1, domain.ilog2(domain.pool_size(recipe)))
        recipe.score = domain.signed_score(recipe)
        recipe.version += 1
        revision = self._commit("generate", recipe, before)
        return ["PASSWORD id=%s value=%s len=%d entropy=%d score=%d rev=%d version=%d" %
                (rid, recipe.password, recipe.length, recipe.entropy,
                 recipe.score, revision, recipe.version)]

    def _materialize(self, recipe):
        pools = []
        for _, alphabet in domain.enabled_pools(recipe):
            pools.append(domain.clean_alphabet(alphabet, recipe.ambiguous))
        chars = []
        state = recipe.seed & 0xFFFFFFFF
        for pool in pools:
            state = _xorshift32(state)
            chars.append(pool[state % len(pool)])
        while len(chars) < recipe.length:
            state = _xorshift32(state)
            index = state % len(pools[state % len(pools)])
            chars.append(pools[state % len(pools)][index])
        for pos in range(len(chars) - 1, 0, -1):
            state = _xorshift32(state)
            swap = state % (pos + 1)
            chars[pos], chars[swap] = chars[swap], chars[pos]
        return "".join(chars)


def _xorshift32(state):
    """Advance a deterministic 32-bit xorshift stream."""
    state &= 0xFFFFFFFF
    state ^= (state << 13) & 0xFFFFFFFF
    state ^= state >> 17
    state ^= (state << 5) & 0xFFFFFFFF
    return state & 0xFFFFFFFF
