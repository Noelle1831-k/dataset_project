"""Indexed in-memory repositories for providers and historical quotes."""


class Registry:
    """Mutable provider table plus append-only quote snapshots."""

    def __init__(self):
        self.providers = []
        self.quotes = []

    def find_provider(self, ident):
        """Return a provider by exact identifier, or None."""
        for provider in self.providers:
            if provider.ident == ident:
                return provider
        return None

    def add_provider(self, provider):
        """Append a validated provider."""
        self.providers.append(provider)
        return len(self.providers)

    def update_discount(self, ident, discount):
        """Replace a provider promotion basis-point value."""
        provider = self.find_provider(ident)
        if provider is not None:
            provider.discount_bp = discount
        return provider

    def add_quotes(self, quotes):
        """Append a complete quote batch."""
        self.quotes.extend(quotes)
        return len(self.quotes)

    def truncate_quotes(self, count):
        """Undo quote appends down to a previous length."""
        if count < len(self.quotes):
            del self.quotes[count:]

    def remove_provider_at(self, index):
        """Undo one provider registration."""
        if 0 <= index < len(self.providers):
            del self.providers[index]

    def provider_count(self):
        """Return the number of registered providers."""
        return len(self.providers)

    def quote_count(self):
        """Return the number of historical fare observations."""
        return len(self.quotes)
