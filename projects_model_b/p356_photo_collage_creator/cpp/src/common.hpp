#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr int MAX_SIDE = 10000;
inline constexpr int MAX_BORDER = 64;
inline constexpr int MAX_COLOR = 16777215;
inline constexpr int MAX_STEPS = 1000000;

struct EngineError {
    std::string code;
    explicit EngineError(const std::string &value) : code(value) {}
};

struct Placement {
    std::string image_id;
    int x = 0;
    int y = 0;
    int w = 1;
    int h = 1;
    int rotation = 0;
    int border = 0;

    i64 area() const {
        return static_cast<i64>(w) * static_cast<i64>(h);
    }
};

struct Canvas {
    std::string canvas_id;
    int width = 1;
    int height = 1;
    int background = 0;
    std::map<std::string, Placement> placements;
    std::vector<std::vector<Placement>> history;

    i64 capacity() const {
        return static_cast<i64>(width) * static_cast<i64>(height);
    }
};

struct FilterSpec {
    int min_w = -1;
    int max_w = -1;
    int rotation = -1;
    int border_min = -1;
    int border_max = -1;
    int limit = 0;
    std::string sort = "id";
};

struct ReportStats {
    i64 images = 0;
    i64 area = 0;
    i64 coverage_bp = 0;
    i64 overlap = 0;
    i64 mean_area = 0;
    i64 median_area = 0;
    i64 p90_area = 0;
    i64 outliers = 0;
    i64 score = 0;
};

std::vector<std::string> lex_tokenize(const std::string &raw);
std::string lex_command(const std::string &token);
std::string lex_id(const std::string &token);
int lex_uint(const std::string &token, int maximum);
std::string lex_field(const std::string &token);
void lex_arity(const std::vector<std::string> &tokens, std::size_t expected);

Canvas dom_canvas(const std::string &canvas_id, int width, int height, int background);
bool dom_fits(const Canvas &canvas, int x, int y, int w, int h);
Placement dom_placement(const Canvas &canvas, const std::string &image_id,
                        int x, int y, int w, int h);
int dom_rotation(int value);

struct Registry {
    std::map<std::string, Canvas> canvases;
};

Canvas &reg_add_canvas(Registry &registry, Canvas canvas);
Canvas &reg_canvas(Registry &registry, const std::string &canvas_id);
Placement &reg_image(Canvas &canvas, const std::string &image_id);
Placement &reg_add_image(Canvas &canvas, Placement placement);
Placement reg_drop_image(Canvas &canvas, const std::string &image_id);
long long reg_total_images(const Registry &registry);

void jrn_record(Canvas &canvas);
int jrn_rollback(Canvas &canvas, int steps);

class OperationEngine {
  public:
    explicit OperationEngine(Registry &registry);
    Canvas &create(const std::string &canvas_id, int width, int height, int background);
    Placement &place(const std::string &canvas_id, const std::string &image_id,
                     int x, int y, int w, int h);
        std::pair<std::string, int> adjust(const std::string &canvas_id,
                                       const std::string &image_id,
                                       const std::string &field, int value);
    Placement remove(const std::string &canvas_id, const std::string &image_id);
    int rollback(const std::string &canvas_id, int steps);
    Registry &repository();

  private:
    Registry &registry_;
};

FilterSpec srch_parse(const std::vector<std::string> &tokens);
bool srch_matches(const Placement &placement, const FilterSpec &spec);
std::vector<const Placement *> srch_select(const Canvas &canvas, const FilterSpec &spec);

i64 met_intersection(const Placement &left, const Placement &right);
i64 met_overlap(const Canvas &canvas);
i64 met_percentile(const std::vector<i64> &ordered, int percent);
ReportStats met_calculate(const Canvas &canvas);
std::string met_render_item(const Placement &placement);
std::string met_render_report(const std::string &canvas_id, const ReportStats &stats,
                              int background);
std::string met_render_create(const Canvas &canvas);
std::string met_render_place(const std::string &canvas_id, const Placement &placement);
std::string met_render_adjust(const std::string &canvas_id, const std::string &image_id,
                              const std::string &field, int value);

}  // namespace engine
