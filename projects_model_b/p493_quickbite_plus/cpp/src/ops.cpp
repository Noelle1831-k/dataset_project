#include "common.hpp"

namespace engine {

namespace {
bool has(const std::map<std::string, std::string> &pairs, const std::string &key) {
    return pairs.find(key) != pairs.end();
}

std::string joinItems(const std::vector<std::string> &items) {
    std::string joined;
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (index != 0) {
            joined.push_back(',');
        }
        joined += items[index];
    }
    return joined;
}
}  // namespace

OperationEngine::OperationEngine(Registry &reg, Journal &log) : reg_(reg), log_(log) {}

Status OperationEngine::dispatch(const std::string &command,
                                 const std::map<std::string, std::string> &pairs,
                                 std::vector<std::string> &lines) {
    if (command == "REGISTER") return registerDish(pairs, lines);
    if (command == "UPDATE") return updateDish(pairs, lines);
    if (command == "REMOVE") return removeDish(pairs, lines);
    if (command == "FILTER") return filterDishes(pairs, lines);
    if (command == "PLAN") return plan(pairs, lines);
    if (command == "ROLLBACK") return rollback(pairs, lines);
    if (command == "REPORT") return report(pairs, lines);
    return Status::Internal;
}

Status OperationEngine::registerDish(const std::map<std::string, std::string> &pairs,
                                     std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"id", "restaurant", "price", "rating", "prep", "cuisine", "diet"})) {
        return Status::BadArg;
    }
    Dish dish;
    if (!domain::buildDish(pairs, dish)) {
        return Status::BadArg;
    }
    if (reg_.get(dish.id) != nullptr) {
        return Status::DupId;
    }
    log_.record(reg_.capture());
    reg_.add(dish);
    std::ostringstream out;
    out << "OK REGISTER id=" << dish.id << " total=" << reg_.dishCount();
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::updateDish(const std::map<std::string, std::string> &pairs,
                                   std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"id", "price", "rating", "prep", "active"}) || !has(pairs, "id")) {
        return Status::BadArg;
    }
    std::string id;
    if (!lexer::decodeToken(pairs.at("id"), 1, 16, id)) {
        return Status::BadArg;
    }
    std::vector<std::string> fields;
    for (const std::string &key : {"price", "rating", "prep", "active"}) {
        if (has(pairs, key)) {
            fields.push_back(key);
        }
    }
    if (fields.empty()) {
        return Status::BadArg;
    }
    Dish *dish = reg_.getMutable(id);
    if (dish == nullptr) {
        return Status::NotFound;
    }
    std::map<std::string, i64> values;
    for (const std::string &key : fields) {
        i64 value = 0;
        bool valid = false;
        if (key == "price") valid = lexer::decodeInt(pairs.at(key), kMinPrice, kMaxPrice, value);
        else if (key == "rating") valid = lexer::decodeInt(pairs.at(key), kMinRating, kMaxRating, value);
        else if (key == "prep") valid = lexer::decodeInt(pairs.at(key), kMinPrep, kMaxPrep, value);
        else valid = lexer::decodeInt(pairs.at(key), 0, 1, value);
        if (!valid) {
            return Status::BadArg;
        }
        values[key] = value;
    }
    log_.record(reg_.capture());
    for (const std::string &key : fields) {
        const i64 value = values.at(key);
        if (key == "price") dish->price = value;
        else if (key == "rating") dish->rating = value;
        else if (key == "prep") dish->prep = value;
        else dish->active = static_cast<int>(value);
    }
    reg_.noteMutation();
    lines.push_back("OK UPDATE " + dish->render());
    return Status::Ok;
}

Status OperationEngine::removeDish(const std::map<std::string, std::string> &pairs,
                                   std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"id"}) || !has(pairs, "id")) {
        return Status::BadArg;
    }
    std::string id;
    if (!lexer::decodeToken(pairs.at("id"), 1, 16, id)) {
        return Status::BadArg;
    }
    if (reg_.get(id) == nullptr) {
        return Status::NotFound;
    }
    log_.record(reg_.capture());
    reg_.remove(id);
    std::ostringstream out;
    out << "OK REMOVE id=" << id << " total=" << reg_.dishCount();
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::filterDishes(const std::map<std::string, std::string> &pairs,
                                     std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"max_price", "min_rating", "cuisine", "diet", "active",
                                 "sort", "order", "limit"})) {
        return Status::BadArg;
    }
    i64 maxPrice = kMaxPrice;
    i64 minRating = kMinRating;
    i64 activeValue = 1;
    i64 limit = 10;
    std::string sortName = "value";
    std::string order = "desc";
    std::string cuisine;
    std::string diet;
    if (has(pairs, "max_price") && !lexer::decodeInt(pairs.at("max_price"), 0, kMaxPrice, maxPrice))
        return Status::BadArg;
    if (has(pairs, "min_rating") && !lexer::decodeInt(pairs.at("min_rating"), 0, kMaxRating, minRating))
        return Status::BadArg;
    if (has(pairs, "active") && !lexer::decodeInt(pairs.at("active"), 0, 1, activeValue))
        return Status::BadArg;
    if (has(pairs, "limit") && !lexer::decodeInt(pairs.at("limit"), 1, 50, limit))
        return Status::BadArg;
    if (has(pairs, "cuisine") && !lexer::decodeToken(pairs.at("cuisine"), 1, 20, cuisine))
        return Status::BadArg;
    if (has(pairs, "diet") && !lexer::decodeToken(pairs.at("diet"), 1, 20, diet))
        return Status::BadArg;
    if (has(pairs, "sort") && !lexer::decodeToken(pairs.at("sort"), 1, 12, sortName))
        return Status::BadArg;
    if (has(pairs, "order") && !lexer::decodeToken(pairs.at("order"), 1, 12, order))
        return Status::BadArg;
    if (sortName != "value" && sortName != "rating" && sortName != "price" &&
        sortName != "prep" && sortName != "id") {
        return Status::BadArg;
    }
    if (order != "asc" && order != "desc") {
        return Status::BadArg;
    }
    std::vector<Dish> rows = search::filterDishes(reg_, maxPrice, minRating, cuisine, diet,
                                                   static_cast<int>(activeValue), sortName, order);
    if (rows.empty()) {
        lines.push_back("EMPTY FILTER matched=0");
        return Status::Ok;
    }
    const std::size_t shown = std::min(rows.size(), static_cast<std::size_t>(limit));
    for (std::size_t index = 0; index < shown; ++index) {
        lines.push_back(rows[index].render(static_cast<int>(index) + 1));
    }
    std::ostringstream end;
    end << "END FILTER matched=" << rows.size() << " shown=" << shown;
    lines.push_back(end.str());
    return Status::Ok;
}

Status OperationEngine::plan(const std::map<std::string, std::string> &pairs,
                             std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"user", "budget", "count", "cuisine", "diet", "mode"}) ||
        !lexer::requireKeys(pairs, {"user", "budget", "count"})) {
        return Status::BadArg;
    }
    std::string user;
    i64 budget = 0;
    i64 count = 0;
    std::string cuisine;
    std::string diet;
    std::string mode = "pickup";
    if (!lexer::decodeToken(pairs.at("user"), 1, 16, user) ||
        !lexer::decodeInt(pairs.at("budget"), 0, 1000000, budget) ||
        !lexer::decodeInt(pairs.at("count"), 1, kMaxCount, count)) {
        return Status::BadArg;
    }
    if (has(pairs, "cuisine") && !lexer::decodeToken(pairs.at("cuisine"), 1, 20, cuisine))
        return Status::BadArg;
    if (has(pairs, "diet") && !lexer::decodeToken(pairs.at("diet"), 1, 20, diet))
        return Status::BadArg;
    if (has(pairs, "mode") && !lexer::decodeToken(pairs.at("mode"), 1, 12, mode))
        return Status::BadArg;
    if (mode != "pickup" && mode != "delivery") {
        return Status::BadArg;
    }
    const i64 fee = mode == "delivery" ? kDeliveryFee : 0;
    if (budget < fee) {
        return Status::Budget;
    }
    search::Selection selection = search::selectPlan(reg_, budget, count, cuisine, diet, fee);
    if (selection.chosen.empty()) {
        return Status::NoMatch;
    }
    Plan record;
    record.user = user;
    for (const Dish &dish : selection.chosen) {
        record.items.push_back(dish.id);
    }
    record.spend = selection.spend;
    record.fee = fee;
    record.total = selection.spend + fee;
    record.value = selection.value;
    record.mode = mode;
    log_.record(reg_.capture());
    reg_.setPlan(record);
    std::ostringstream out;
    out << "OK PLAN user=" << user << " items=" << joinItems(record.items)
        << " count=" << record.items.size() << " spend=" << record.spend
        << " fee=" << record.fee << " total=" << record.total << " value=" << record.value;
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::rollback(const std::map<std::string, std::string> &pairs,
                                 std::vector<std::string> &lines) {
    if (!lexer::onlyKeys(pairs, {"steps"})) {
        return Status::BadArg;
    }
    i64 steps = 1;
    if (has(pairs, "steps") && !lexer::decodeInt(pairs.at("steps"), 1, 50, steps)) {
        return Status::BadArg;
    }
    const std::size_t actual = log_.rollback(reg_, static_cast<std::size_t>(steps));
    if (actual == 0) {
        return Status::Empty;
    }
    std::ostringstream out;
    out << "OK ROLLBACK rolled=" << actual << " remaining=" << log_.size()
        << " dishes=" << reg_.dishCount() << " plans=" << reg_.planCount();
    lines.push_back(out.str());
    return Status::Ok;
}

Status OperationEngine::report(const std::map<std::string, std::string> &pairs,
                               std::vector<std::string> &lines) {
    if (!pairs.empty()) {
        return Status::BadArg;
    }
    lines = metrics::reportLines(reg_, log_);
    return Status::Ok;
}

}  // namespace engine
