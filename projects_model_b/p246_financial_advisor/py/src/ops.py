"""Stateful register/advise operations and concentration policy."""

from domain import (
    MAX_AMOUNT,
    MAX_ID,
    PRODUCTS,
    build_client,
    compatible,
    free_budget,
    invested,
    score_of,
)
from lexer import check_ident, parse_int


class OperationEngine:
    """Mutating operations bound to one registry and one journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a client; return (error_code_or_None, output_lines)."""
        client = build_client(fields)
        if self.registry.find(client.cid) is not None:
            return "DUP", []
        self.journal.record(self.registry.snapshot())
        self.registry.add(client)
        return None, ["OK REGISTER client={0} budget={1} risk={2}".format(
            client.cid, client.budget, client.risk)]

    def advise(self, fields):
        """Apply an allocation under risk and budget policy."""
        cid = check_ident(fields["client"], MAX_ID)
        product = fields["product"]
        if product not in PRODUCTS:
            return "PRODUCT", []
        amount = parse_int(fields["amount"], 1, MAX_AMOUNT)
        client = self.registry.find(cid)
        if client is None:
            return "NOT_FOUND", []
        if not compatible(client.risk, product):
            return "POLICY", []
        if amount > free_budget(client):
            return "BUDGET", []
        self.journal.record(self.registry.snapshot())
        client.allocations[product] += amount
        total = invested(client)
        free = client.budget - total
        lines = ["OK ADVISE client={0} product={1} amount={2} free={3} score={4}".format(
            client.cid, product, amount, free, score_of(client))]
        if client.budget > 0 and total * 100 // client.budget >= 80:
            pct = total * 100 // client.budget
            lines.append("ALERT CONCENTRATION pct={0}".format(pct))
        return None, lines
