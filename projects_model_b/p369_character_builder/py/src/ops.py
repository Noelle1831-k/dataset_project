"""Stateful character mutations, policy checks and canonical confirmations."""

from domain import (CLASSES, ITEMS, RACES, SLOTS, STATS, apply_experience,
                    build_character, validate_item_for_slot)
from lexer import (LexError, decode_enum, decode_identifier, decode_int,
                   require_keys)


class EngineError(Exception):
    """A recoverable domain failure with a stable error code."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code
        self.detail = detail


class OperationEngine:
    """Applies validated commands and journals each successful mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _checked(self, args, required, optional=()):
        try:
            return require_keys(args, required, optional)
        except LexError as exc:
            raise EngineError(exc.args[0], "") from exc

    def create(self, args):
        """Create a fresh level-one sheet after validating all arguments."""
        clean = self._checked(args, ("id", "name", "race", "class"))
        try:
            ident = decode_identifier(clean["id"])
            name = decode_identifier(clean["name"])
            race = decode_enum(clean["race"], RACES)
            klass = decode_enum(clean["class"], CLASSES)
        except LexError as exc:
            raise EngineError("BAD_ARG", "") from exc
        character = build_character(ident, name, race, klass)
        if not self.registry.add(character):
            raise EngineError("EXISTS", f"id={ident}")
        self.journal.record("CREATE")
        return [f"OK CREATE id={ident} level=1 xp=0 points=3 score={character.score()}"]

    def train(self, args):
        """Grant experience or spend points; mode is selected by key presence."""
        clean = self._checked(args, ("id",), ("xp", "stat", "points"))
        ident = self._ident(clean)
        character = self._found(ident)
        if "xp" in clean and "stat" not in clean and "points" not in clean:
            try:
                gain = decode_int(clean["xp"], 1, 5000)
            except LexError as exc:
                raise EngineError("BAD_ARG", "") from exc
            apply_experience(character, gain)
            self.journal.record("TRAIN_XP")
            return [f"OK TRAIN id={ident} xp_gain={gain} level={character.level} "
                    f"xp={character.xp} points={character.points}"]
        if "stat" in clean and "points" in clean and "xp" not in clean:
            try:
                stat = decode_enum(clean["stat"], STATS)
                amount = decode_int(clean["points"], 1, 999)
            except LexError as exc:
                raise EngineError("BAD_ARG", "") from exc
            if amount > character.points:
                raise EngineError("POLICY", f"points={character.points}")
            character.points -= amount
            character.stats[stat] += amount
            self.journal.record("TRAIN_STAT")
            return [f"OK TRAIN id={ident} stat={stat} gain={amount} "
                    f"level={character.level} xp={character.xp} points={character.points}"]
        raise EngineError("BAD_ARG", "")

    def equip(self, args):
        """Replace one slot, adjusting effective stats by the item delta."""
        clean = self._checked(args, ("id", "slot", "item"))
        ident = self._ident(clean)
        character = self._found(ident)
        try:
            slot = decode_enum(clean["slot"], SLOTS)
            item = clean["item"].upper()
        except LexError as exc:
            raise EngineError("BAD_ARG", "") from exc
        if item not in ITEMS and item != "NONE":
            raise EngineError("BAD_ARG", "")
        if not validate_item_for_slot(item, slot):
            raise EngineError("BAD_ARG", "")
        old = character.equipment[slot]
        if old != "NONE":
            stat, amount = ITEMS[old][1], ITEMS[old][2]
            character.stats[stat] -= amount
        if item != "NONE":
            stat, amount = ITEMS[item][1], ITEMS[item][2]
            character.stats[stat] += amount
        character.equipment[slot] = item
        self.journal.record("EQUIP")
        bonus = 0 if item == "NONE" else ITEMS[item][2]
        return [f"OK EQUIP id={ident} slot={slot} item={item} bonus={bonus}"]

    def remove(self, args):
        """Delete a character, keeping its deletion in rollback history."""
        clean = self._checked(args, ("id",))
        ident = self._ident(clean)
        if not self.registry.remove(ident):
            raise EngineError("NOT_FOUND", f"id={ident}")
        self.journal.record("REMOVE")
        return [f"OK REMOVE id={ident}"]

    def rollback(self, args):
        """Replay a prior registry frame by undoing N successful mutations."""
        clean = self._checked(args, ("n",))
        try:
            steps = decode_int(clean["n"], 1, 10000)
        except LexError as exc:
            raise EngineError("BAD_ARG", "") from exc
        if self.journal.available() == 0:
            raise EngineError("EMPTY", "history=0")
        remaining = self.journal.rollback(steps)
        if remaining is None:
            raise EngineError("BAD_ARG", f"history={self.journal.available()}")
        return [f"OK ROLLBACK n={steps} remaining={remaining}"]

    def inspect(self, args):
        """Render a canonical one-line sheet with effective attributes."""
        clean = self._checked(args, ("id",))
        ident = self._ident(clean)
        character = self._found(ident)
        fields = [f"CHAR id={ident}", f"name={character.name}",
                  f"race={character.race}", f"class={character.klass}",
                  f"level={character.level}", f"xp={character.xp}",
                  f"points={character.points}"]
        for stat in STATS:
            fields.append(f"{stat}={character.stats[stat]}")
        for slot in SLOTS:
            fields.append(f"{slot}={character.equipment[slot]}")
        fields.append(f"score={character.score()}")
        return [" ".join(fields)]

    def _ident(self, args):
        try:
            return decode_identifier(args["id"])
        except LexError as exc:
            raise EngineError("BAD_ARG", "") from exc

    def _found(self, ident):
        character = self.registry.get(ident)
        if character is None:
            raise EngineError("NOT_FOUND", f"id={ident}")
        return character
