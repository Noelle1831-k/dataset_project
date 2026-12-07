#include "app.hpp"

#include <sstream>

namespace query {

std::vector<const Doc *> docsOfType(const State &state, const std::string &type) {
    std::vector<const Doc *> result;
    for (size_t i = 0; i < state.docs.size(); i += 1) {
        if (state.docs[i].type == type) {
            result.push_back(&state.docs[i]);
        }
    }
    return result;
}

std::vector<int> blockCosts(const State &state) {
    std::vector<int> costs;
    for (size_t i = 0; i < state.docs.size(); i += 1) {
        const Doc &doc = state.docs[i];
        for (size_t j = 0; j < doc.blocks.size(); j += 1) {
            costs.push_back(store::blockCost(doc.blocks[j].kind, doc.blocks[j].units));
        }
    }
    return costs;
}

std::vector<int> paginate(const Doc &doc) {
    std::vector<int> pages;
    int capacity = store::pageCapacity(doc);
    int current = 0;
    for (size_t index = 0; index < doc.blocks.size(); index += 1) {
        const Block &block = doc.blocks[index];
        int cost = store::blockCost(block.kind, block.units);
        if (block.kind == "TEXT") {
            int left = cost;
            while (left > 0) {
                int space = capacity - current;
                if (space == 0) {
                    pages.push_back(current);
                    current = 0;
                    continue;
                }
                int take = left > space ? space : left;
                current += take;
                left -= take;
                if (left > 0) {
                    pages.push_back(current);
                    current = 0;
                }
            }
        } else {
            if (current > 0 && cost > capacity - current) {
                pages.push_back(current);
                current = 0;
            }
            int left = cost;
            while (left > capacity) {
                pages.push_back(capacity);
                left -= capacity;
            }
            current += left;
        }
    }
    if (current > 0) {
        pages.push_back(current);
    }
    return pages;
}

std::string formatPage(const Doc &doc) {
    std::vector<int> pages = paginate(doc);
    std::ostringstream out;
    out << "PAGE " << doc.id << " pages=" << pages.size()
        << " used=" << store::docCost(doc) << " fill=";
    if (pages.empty()) {
        out << "-";
    } else {
        for (size_t i = 0; i < pages.size(); i += 1) {
            if (i > 0) {
                out << ",";
            }
            out << pages[i];
        }
    }
    return out.str();
}

}
