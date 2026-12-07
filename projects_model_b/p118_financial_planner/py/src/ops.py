"""Stateful operations, budget policy and goal threshold alerts."""

import domain
import lexer
from domain import DomainError, MAX_CENTS, MAX_DAY, STATUS_MET


class OperationEngine:
    """Applies mutating commands and returns the lines to print."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.handlers = {
            "ACCOUNT": self.do_account,
            "BUDGET": self.do_budget,
            "ENTRY": self.do_entry,
            "GOAL": self.do_goal,
            "FUND": self.do_fund,
            "REMOVE": self.do_remove,
            "ROLLBACK": self.do_rollback,
        }

    def apply(self, command, tokens):
        """Dispatch one mutating command."""
        handler = self.handlers.get(command)
        if handler is None:
            raise DomainError("BAD_SYNTAX")
        return handler(tokens)

    def do_account(self, tokens):
        """ACCOUNT id name type [open] -> registers a wallet/account."""
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"id", "name", "type", "open"}),
            ("id", "name", "type"),
        )
        account_id = lexer.decode_name(pairs["id"])
        name = lexer.decode_name(pairs["name"])
        kind = lexer.decode_choice(pairs["type"], domain.ACCOUNT_TYPES)
        opened = 0
        if "open" in pairs:
            opened = lexer.decode_int(pairs["open"], 0, MAX_DAY)
        if account_id in self.registry.accounts:
            raise DomainError("DUPLICATE")
        self.journal.record("accounts", account_id, None)
        self.registry.add_account(domain.make_account(account_id, name, kind, opened))
        return [f"OK ACCOUNT id={account_id} name={name} type={kind}"]

    def do_budget(self, tokens):
        """BUDGET cat limit -> upserts a monthly category cap."""
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"cat", "limit"}), ("cat", "limit")
        )
        category = lexer.decode_name(pairs["cat"])
        limit = lexer.decode_int(pairs["limit"], 1, MAX_CENTS)
        previous = self.registry.budgets.get(category)
        self.journal.record("budgets", category, previous)
        self.registry.put_budget(domain.make_budget(category, limit))
        return [f"OK BUDGET cat={category} limit={limit}"]

    def do_entry(self, tokens):
        """ENTRY id acct kind cat amt day -> records income or expense."""
        pairs = lexer.require(
            lexer.parse_pairs(
                tokens, {"id", "acct", "kind", "cat", "amt", "day"}
            ),
            ("id", "acct", "kind", "cat", "amt", "day"),
        )
        entry_id = lexer.decode_name(pairs["id"])
        account_id = lexer.decode_name(pairs["acct"])
        kind = lexer.decode_choice(pairs["kind"], domain.ENTRY_KINDS)
        category = lexer.decode_name(pairs["cat"])
        amount = lexer.decode_int(pairs["amt"], 1, MAX_CENTS)
        day = lexer.decode_int(pairs["day"], 0, MAX_DAY)
        if entry_id in self.registry.entries:
            raise DomainError("DUPLICATE")
        self.registry.account(account_id)
        entry = domain.make_entry(entry_id, account_id, kind, category, amount, day)
        self.journal.record("entries", entry_id, None)
        self.registry.add_entry(entry)
        lines = [f"OK ENTRY id={entry_id} kind={kind} amt={amount} cat={category} day={day}"]
        if kind == "expense":
            lines.extend(self.check_budget(category))
        return lines

    def check_budget(self, category):
        """Emit an alert when spend strictly exceeds a configured limit."""
        budget = self.registry.budgets.get(category)
        if budget is None:
            return []
        spend = self.registry.category_spend(category)
        limit = budget["limit"]
        if spend <= limit:
            return []
        return [
            f"ALERT BUDGET_EXCEEDED cat={category} spend={spend} "
            f"limit={limit} util_bp={domain.util_bp(spend, limit)}"
        ]

    def do_goal(self, tokens):
        """GOAL id name target by -> registers a savings goal."""
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"id", "name", "target", "by"}),
            ("id", "name", "target", "by"),
        )
        goal_id = lexer.decode_name(pairs["id"])
        name = lexer.decode_name(pairs["name"])
        target = lexer.decode_int(pairs["target"], 1, MAX_CENTS)
        deadline = lexer.decode_int(pairs["by"], 0, MAX_DAY)
        if goal_id in self.registry.goals:
            raise DomainError("DUPLICATE")
        self.journal.record("goals", goal_id, None)
        self.registry.add_goal(domain.make_goal(goal_id, name, target, deadline))
        return [f"OK GOAL id={goal_id} target={target} by={deadline}"]

    def do_fund(self, tokens):
        """FUND goal amt -> contributes to a goal, journaling its prior snapshot."""
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"goal", "amt"}), ("goal", "amt")
        )
        goal_id = lexer.decode_name(pairs["goal"])
        amount = lexer.decode_int(pairs["amt"], 1, MAX_CENTS)
        goal = self.registry.goal(goal_id)
        was_met = domain.goal_status(goal) == STATUS_MET
        self.journal.record("goals", goal_id, goal)
        goal["funded"] += amount
        progress = domain.util_bp(goal["funded"], goal["target"])
        lines = [
            f"OK FUND goal={goal_id} amt={amount} funded={goal['funded']} progress_bp={progress}"
        ]
        if not was_met and domain.goal_status(goal) == STATUS_MET:
            lines.append(
                f"ALERT GOAL_MET id={goal_id} funded={goal['funded']} target={goal['target']}"
            )
        return lines

    def do_remove(self, tokens):
        """REMOVE id kind -> journals and deletes an account, entry or goal."""
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"id", "kind"}), ("id", "kind")
        )
        entity_id = lexer.decode_name(pairs["id"])
        kind = lexer.decode_choice(pairs["kind"], ("account", "entry", "goal"))
        collection = {"account": "accounts", "entry": "entries", "goal": "goals"}[kind]
        previous = self.registry.lookup(collection, entity_id)
        if previous is None:
            raise DomainError("NOT_FOUND")
        self.journal.record(collection, entity_id, previous)
        self.registry.drop(collection, entity_id)
        return [f"OK REMOVE kind={kind} id={entity_id}"]

    def do_rollback(self, tokens):
        """ROLLBACK n -> replay the newest n journal records backwards."""
        pairs = lexer.require(lexer.parse_pairs(tokens, {"n"}), ("n",))
        requested = lexer.decode_int(pairs["n"], 1, 1000000000)
        if self.journal.depth() == 0:
            raise DomainError("EMPTY")
        undone = self.journal.rollback(requested)
        return [
            f"ROLLBACK undone={undone} requested={requested} journal={self.journal.depth()}"
        ]
