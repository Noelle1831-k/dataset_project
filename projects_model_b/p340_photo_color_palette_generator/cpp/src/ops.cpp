#include "common.hpp"

namespace engine {

namespace {

std::string identity(const Command &cmd) {
    std::string id = arg_text(cmd, "id");
    if (!valid_id(id)) fail(Status::BadArg);
    return id;
}

std::string lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

} // namespace

std::vector<std::string> OperationEngine::load(const Command &cmd) {
    std::string id = identity(cmd);
    std::string name = arg_text(cmd, "name");
    if (!valid_name(name)) fail(Status::BadArg);
    Photo *before = registry_.get(id);
    if (before == nullptr && registry_.size() >= static_cast<std::size_t>(MAX_PHOTOS)) {
        fail(Status::Limit);
    }
    std::optional<Photo> snapshot;
    if (before != nullptr) snapshot = before->clone();
    journal_.record(id, snapshot);
    Photo fresh;
    fresh.id = id;
    fresh.name = name;
    registry_.put(fresh);
    return {"OK LOAD id=" + id + " name=" + name};
}

std::vector<std::string> OperationEngine::pixel(const Command &cmd) {
    std::string id = identity(cmd);
    Photo &photo = registry_.require(id);
    std::string code = parse_hex(arg_text(cmd, "hex"));
    i64 amount = arg_int(cmd, "count", 1, 100000, 1);
    if (photo.colors.find(code) == photo.colors.end() &&
        photo.colors.size() >= static_cast<std::size_t>(MAX_COLORS)) {
        fail(Status::Limit);
    }
    if (photo.total + amount > MAX_TOTAL) fail(Status::Limit);
    journal_.record(id, photo.clone());
    photo.add_samples(code, amount);
    std::string alert = photo.colors.size() >= MAX_COLORS ? "capacity" : "none";
    return {"OK PIXEL id=" + id + " hex=#" + code + " added=" + std::to_string(amount) +
            " total=" + std::to_string(photo.total) +
            " colors=" + std::to_string(photo.colors.size()) + " alert=" + alert};
}

std::vector<std::string> OperationEngine::generate(const Command &cmd) {
    Photo &photo = registry_.require(identity(cmd));
    std::size_t top = static_cast<std::size_t>(arg_int(cmd, "top", 1, 32, 5));
    std::string mode = lower(cmd.has("mode") ? cmd.args.at("mode") : "dominant");
    if (!valid_mode(mode)) fail(Status::BadArg);
    if (photo.colors.empty()) fail(Status::Empty);
    return render_palette(photo, top_colors(photo, top), mode);
}

std::vector<std::string> OperationEngine::filter(const Command &cmd) {
    Photo &photo = registry_.require(identity(cmd));
    int low = static_cast<int>(arg_int(cmd, "min_lum", 0, 255, 0));
    int high = static_cast<int>(arg_int(cmd, "max_lum", 0, 255, 255));
    if (low > high) fail(Status::BadArg);
    std::string order = lower(cmd.has("sort") ? cmd.args.at("sort") : "hex");
    if (order != "count" && order != "lum" && order != "hue" && order != "hex") {
        fail(Status::BadArg);
    }
    std::size_t top = static_cast<std::size_t>(arg_int(cmd, "top", 1, 64, 10));
    FilterResult scan = filter_colors(photo, low, high, order, top);
    return render_filter(photo, scan.matched, scan.rows, order);
}

std::vector<std::string> OperationEngine::inspect(const Command &cmd) {
    Photo &photo = registry_.require(identity(cmd));
    return render_inspect(photo);
}

std::vector<std::string> OperationEngine::rollback(const Command &cmd) {
    std::string id = identity(cmd);
    std::size_t steps = static_cast<std::size_t>(arg_int(cmd, "steps", 1, 64, 1));
    if (journal_.pending(id) == 0) fail(Status::Empty);
    auto result = journal_.rollback(id, steps, registry_);
    std::string active = registry_.has(id) ? "yes" : "no";
    return {"OK ROLLBACK id=" + id + " applied=" + std::to_string(result.first) +
            " remaining=" + std::to_string(result.second) + " active=" + active};
}

std::vector<std::string> OperationEngine::rank(const Command &cmd) {
    std::size_t top = static_cast<std::size_t>(arg_int(cmd, "top", 1, 64, 5));
    return render_leaderboard(leaderboard(registry_, top));
}

std::vector<std::string> OperationEngine::dispatch(const Command &cmd) {
    if (cmd.verb == "LOAD") return load(cmd);
    if (cmd.verb == "PIXEL") return pixel(cmd);
    if (cmd.verb == "GENERATE") return generate(cmd);
    if (cmd.verb == "FILTER") return filter(cmd);
    if (cmd.verb == "INSPECT") return inspect(cmd);
    if (cmd.verb == "ROLLBACK") return rollback(cmd);
    if (cmd.verb == "LEADERBOARD") return rank(cmd);
    fail(Status::Syntax);
}

} // namespace engine
