#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const char *dom_kind_name(ActionKind kind) {
  switch (kind) {
    case ActionKind::Invest:
      return "INVEST";
    case ActionKind::Price:
      return "PRICE";
    case ActionKind::Hire:
      return "HIRE";
    case ActionKind::Cut:
      return "CUT";
    case ActionKind::Market:
      return "MARKET";
    default:
      return "INVEST";
  }
}

bool dom_kind_of(const string &text, ActionKind &out) {
  const string upper = lex_upper(text);
  if (upper == "INVEST") {
    out = ActionKind::Invest;
    return true;
  }
  if (upper == "PRICE") {
    out = ActionKind::Price;
    return true;
  }
  if (upper == "HIRE") {
    out = ActionKind::Hire;
    return true;
  }
  if (upper == "CUT") {
    out = ActionKind::Cut;
    return true;
  }
  if (upper == "MARKET") {
    out = ActionKind::Market;
    return true;
  }
  return false;
}

Company dom_create(i64 cash, i64 revenue, i64 opex) {
  Company company;
  company.cash = cash;
  company.revenue = revenue;
  company.opex = opex;
  company.price_bp = 10000;
  company.staff = 0;
  company.market_bp = 10000;
  company.turn = kTurnStart;
  company.bankrupt = false;
  return company;
}

i64 dom_revenue_rate(const Company &company) {
  const i64 elastic = 10000 - lex_idiv(company.price_bp - 10000, 4);
  const i64 gross = lex_idiv(company.revenue * elastic, 10000);
  return lex_idiv(gross * company.market_bp, 10000);
}

i64 dom_profit_rate(const Company &company) {
  return dom_revenue_rate(company) - company.opex;
}

i64 dom_score(const Company &company) {
  return lex_idiv(company.cash, 1000) + lex_idiv(dom_profit_rate(company), 100)
         + lex_idiv(company.market_bp - 10000, 20);
}

i64 dom_margin_bp(const Company &company) {
  const i64 gross = dom_revenue_rate(company);
  return gross > 0 ? lex_idiv(dom_profit_rate(company) * 10000, gross) : 0;
}

string dom_verdict(const Company &company) {
  if (company.bankrupt) {
    return "BANKRUPT";
  }
  const i64 profit = dom_profit_rate(company);
  if (profit > 0) {
    return "PROFITABLE";
  }
  if (profit == 0) {
    return "BREAKEVEN";
  }
  return "LOSS";
}

string dom_status_label(const Company &company) {
  return company.bankrupt ? "BANKRUPT" : "ACTIVE";
}

string dom_validate(const Company &company, ActionKind kind, i64 amount) {
  if (kind == ActionKind::Price) {
    if (amount < kPriceMin || amount > kPriceMax) {
      return "RANGE";
    }
    return "";
  }
  if (amount < 1 || amount > kAmountMax) {
    return "RANGE";
  }
  if (kind == ActionKind::Hire && amount > kHireMax) {
    return "RANGE";
  }
  if (kind == ActionKind::Cut && amount > company.opex) {
    return "RANGE";
  }
  if (kind == ActionKind::Market && amount > company.cash) {
    return "RANGE";
  }
  return "";
}

void dom_apply(Company &company, ActionKind kind, i64 amount) {
  if (kind == ActionKind::Invest) {
    company.cash -= amount;
    company.revenue += amount * 4 / 100;
    company.market_bp = lex_clamp(company.market_bp + amount / 1000,
                                  kMarketMin, kMarketMax);
  } else if (kind == ActionKind::Price) {
    company.price_bp = amount;
    if (amount > 10000) {
      company.market_bp = lex_clamp(company.market_bp - (amount - 10000) / 200,
                                    kMarketMin, kMarketMax);
    }
  } else if (kind == ActionKind::Hire) {
    company.staff += amount;
    company.opex += amount * 3000;
    company.revenue += amount * 1500;
  } else if (kind == ActionKind::Cut) {
    company.opex -= amount;
    company.cash -= amount * 15 / 100;
    company.market_bp = lex_clamp(company.market_bp - amount / 2000,
                                  kMarketMin, kMarketMax);
  } else if (kind == ActionKind::Market) {
    company.cash -= amount;
    company.market_bp = lex_clamp(company.market_bp + amount / 500,
                                  kMarketMin, kMarketMax);
  }
  if (company.cash < 0) {
    company.bankrupt = true;
  }
}

}  // namespace engine
