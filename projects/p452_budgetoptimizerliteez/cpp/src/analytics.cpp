#include "app.hpp"

long long medianOf(std::vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t mid = (values.size() - 1) / 2;
    return values[mid];
}

std::vector<std::string> handleStats(Store &st) {
    long long income = 0;
    long long expense = 0;
    int incomeCount = 0;
    int expenseCount = 0;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        const Entry &entry = st.items[i];
        if (entry.kind == 'I') {
            income += entry.cents;
            incomeCount += 1;
        } else {
            expense += entry.cents;
            expenseCount += 1;
        }
    }
    long long mean = expenseCount > 0 ? expense / expenseCount : 0;
    std::vector<long long> amounts = expenseAmounts(st);
    std::map<std::string, long long> totals = spendingByCategory(st);

    std::string topCat = "-";
    long long topSpent = 0;
    for (std::map<std::string, long long>::iterator it = totals.begin(); it != totals.end(); ++it) {
        long long spent = it->second;
        if (spent > topSpent || (spent == topSpent && (topCat == "-" || it->first < topCat))) {
            topCat = it->first;
            topSpent = spent;
        }
    }

    int over = 0;
    for (std::map<std::string, long long>::iterator it = st.goals.begin(); it != st.goals.end(); ++it) {
        long long spent = 0;
        std::map<std::string, long long>::iterator found = totals.find(it->first);
        if (found != totals.end()) {
            spent = found->second;
        }
        if (spent > it->second) {
            over += 1;
        }
    }

    std::vector<std::string> lines;
    lines.push_back("STATS income " + std::to_string(income));
    lines.push_back("STATS expense " + std::to_string(expense));
    lines.push_back("STATS net " + std::to_string(income - expense));
    lines.push_back("STATS counts " + std::to_string(incomeCount) + " "
                    + std::to_string(expenseCount));
    lines.push_back("STATS mean " + std::to_string(mean));
    lines.push_back("STATS median " + std::to_string(medianOf(amounts)));
    lines.push_back("STATS goals " + std::to_string(st.goals.size()) + " "
                    + std::to_string(over));
    lines.push_back("STATS top " + topCat + " " + std::to_string(topSpent));

    std::vector<std::pair<std::string, long long> > ranked;
    for (std::map<std::string, long long>::iterator it = totals.begin(); it != totals.end(); ++it) {
        ranked.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(ranked.begin(), ranked.end(),
              [](const std::pair<std::string, long long> &a,
                 const std::pair<std::string, long long> &b) {
                  if (a.second != b.second) {
                      return a.second > b.second;
                  }
                  return a.first < b.first;
              });
    for (size_t i = 0; i < ranked.size(); i += 1) {
        long long spent = ranked[i].second;
        long long points = expense > 0 ? (spent * 10000) / expense : 0;
        lines.push_back("BREAK " + ranked[i].first + " " + std::to_string(spent) + " "
                        + std::to_string(points));
    }

    for (std::map<std::string, long long>::iterator it = st.goals.begin(); it != st.goals.end(); ++it) {
        long long spent = 0;
        std::map<std::string, long long>::iterator found = totals.find(it->first);
        if (found != totals.end()) {
            spent = found->second;
        }
        if (spent > it->second) {
            lines.push_back("ALERT " + it->first + " " + std::to_string(spent) + " "
                            + std::to_string(it->second));
        }
    }
    return lines;
}
