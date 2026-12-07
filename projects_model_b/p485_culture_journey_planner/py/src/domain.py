"""Cultural-site entities, enum-like categories and invariant builders."""
from dataclasses import dataclass, replace
CATEGORIES = ("museum", "landmark", "festival", "gallery", "heritage")

@dataclass
class Site:
    sid: str
    country: str
    city: str
    category: str
    rating: int
    cost: int

    def line(self):
        return f"{self.sid} {self.country} {self.city} {self.category} {self.rating} {self.cost}"

def category_ok(value):
    return value in CATEGORIES

def build_site(sid, country, city, category, rating, cost):
    if not category_ok(category) or not 0 <= rating <= 100 or not 0 <= cost <= 1000000:
        return None
    return Site(sid, country, city, category, rating, cost)

def copy_site(site):
    return replace(site)

def score_for(site):
    return site.rating * 100 + (1000000 - site.cost) // 1000

def canonical_site(site):
    return f"SITE id={site.sid} country={site.country} city={site.city} category={site.category} rating={site.rating} cost={site.cost} score={score_for(site)}"
