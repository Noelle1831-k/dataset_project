"""Integer-only statistical rollups and REPORT rendering."""
from __future__ import annotations

import domain
import lexer
import registry


class MetricsCalculator:
    """Computes stable aggregate statistics for a selected offer set."""

    def __init__(self, offers: list[domain.Offer]) -> None:
        self.offers = offers
        self.landed = sorted(offer.landed for offer in offers)

    def mean_landed(self) -> int:
        """Arithmetic mean with truncating integer division."""
        return sum(self.landed) // len(self.landed)

    def median_landed(self) -> int:
        """Lower median, avoiding any fractional or rounding tie."""
        return self.landed[(len(self.landed) - 1) // 2]

    def p90_landed(self) -> int:
        """Nearest-rank 90th percentile over the ascending cost list."""
        index = (9 * len(self.landed) + 9) // 10 - 1
        return self.landed[index]

    def average_rating(self) -> int:
        """Average reliability in basis points, floored."""
        total = 0
        for offer in self.offers:
            total += offer.rating
        return total // len(self.offers)

    def outlier_count(self) -> int:
        """Count costs strictly above twice the lower median."""
        threshold = 2 * self.median_landed()
        return sum(1 for value in self.landed if value > threshold)


def render_report(repo: registry.Repository, tokens: list[str]) -> list[str]:
    """Build a one-line integer report for all offers or one product."""
    product_id: str | None = None
    if len(tokens) > 1:
        raise domain.DomainError(domain.BAD_SYNTAX)
    if tokens:
        pair = lexer.split_pair(tokens[0])
        if pair is None:
            raise domain.DomainError(domain.BAD_SYNTAX)
        key, raw = pair
        if key != "product" or not lexer.valid_ident(raw, domain.PRODUCT_ID_MAX):
            raise domain.DomainError(domain.BAD_ARG)
        product_id = raw
    offers = repo.for_product(product_id) if product_id is not None else repo.all()
    if not offers:
        raise domain.DomainError(domain.EMPTY)
    metrics = MetricsCalculator(offers)
    products, retailers = repo.counts(offers)
    instock = sum(1 for offer in offers if offer.stock > 0)
    scope = product_id if product_id is not None else "all"
    line = (
        f"REPORT scope={scope} offers={len(offers)} products={products} "
        f"retailers={retailers} instock={instock} "
        f"mean_landed={metrics.mean_landed()} "
        f"median_landed={metrics.median_landed()} "
        f"p90_landed={metrics.p90_landed()} "
        f"min_landed={metrics.landed[0]} max_landed={metrics.landed[-1]} "
        f"avg_rating={metrics.average_rating()} "
        f"outliers={metrics.outlier_count()}"
    )
    return [line]
