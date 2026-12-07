#include "common.h"

#define VAR_POOL (MAX_OBS * MAX_VARS)

int64_t srch_isqrt(int64_t value)
{
    int64_t guess = 0;
    int64_t next = 0;

    if (value <= 0) {
        return 0;
    }
    if (value < 4) {
        return 1;
    }
    guess = value / 2;
    for (;;) {
        next = (guess + value / guess) / 2;
        if (next >= guess) {
            return guess;
        }
        guess = next;
    }
}

int64_t srch_trunc_div(int64_t numerator, int64_t denominator)
{
    bool negative = false;
    int64_t quotient = 0;

    if (denominator == 0) {
        return 0;
    }
    negative = (numerator < 0) != (denominator < 0);
    quotient = (numerator < 0 ? -numerator : numerator) /
               (denominator < 0 ? -denominator : denominator);
    return negative ? -quotient : quotient;
}

static const Field *row_cell(const Obs *row, const char *name)
{
    int index = 0;

    for (index = 0; index < row->count; index += 1) {
        if (strcmp(row->fields[index].name, name) == 0) {
            return &row->fields[index];
        }
    }
    return NULL;
}

static bool srch_has_var(const Registry *reg, const char *name)
{
    int index = 0;
    bool found = false;

    for (index = 0; index < reg->count && !found; index += 1) {
        if (row_cell(&reg->rows[index], name) != NULL) {
            found = true;
        }
    }
    return found;
}

StatusCode srch_correlate(const Registry *reg, const char *left,
                          const char *right, CorrResult *out, CliErr *err)
{
    int64_t n = 0;
    int64_t sx = 0;
    int64_t sy = 0;
    int64_t sxx = 0;
    int64_t syy = 0;
    int64_t sxy = 0;
    int64_t var_x = 0;
    int64_t var_y = 0;
    int64_t root_x = 0;
    int64_t root_y = 0;
    int64_t numerator = 0;
    int64_t denominator = 0;
    int64_t magnitude_bp = 0;
    int index = 0;

    if (strcmp(left, right) == 0) {
        return err_set(err, "ARG");
    }
    if (!srch_has_var(reg, left)) {
        return err_set(err, "NO_VAR");
    }
    if (!srch_has_var(reg, right)) {
        return err_set(err, "NO_VAR");
    }
    for (index = 0; index < reg->count; index += 1) {
        const Field *x = row_cell(&reg->rows[index], left);
        const Field *y = row_cell(&reg->rows[index], right);
        if (x != NULL && y != NULL) {
            n += 1;
            sx += x->value;
            sy += y->value;
            sxx += x->value * x->value;
            syy += y->value * y->value;
            sxy += x->value * y->value;
        }
    }
    if (n < 2) {
        return err_set(err, "INSUFFICIENT");
    }
    var_x = n * sxx - sx * sx;
    var_y = n * syy - sy * sy;
    if (var_x <= 0 || var_y <= 0) {
        return err_set(err, "DEGENERATE");
    }
    root_x = srch_isqrt(var_x);
    root_y = srch_isqrt(var_y);
    if (root_x == 0 || root_y == 0) {
        return err_set(err, "DEGENERATE");
    }
    numerator = n * sxy - sx * sy;
    denominator = root_x * root_y;
    magnitude_bp = (numerator < 0 ? -numerator : numerator) * BASIS_POINTS /
                   denominator;
    if (magnitude_bp > BASIS_POINTS) {
        magnitude_bp = BASIS_POINTS;
    }
    memset(out, 0, sizeof(CorrResult));
    memcpy(out->a, left, strlen(left) + 1);
    memcpy(out->b, right, strlen(right) + 1);
    out->n = n;
    out->r_bp = numerator < 0 ? -magnitude_bp : magnitude_bp;
    out->dir = dom_direction(out->r_bp);
    out->klass = dom_classify(out->r_bp);
    return ST_OK;
}

static bool corr_before(const CorrResult *left, const CorrResult *right)
{
    int64_t left_mag = dom_magnitude(left->r_bp);
    int64_t right_mag = dom_magnitude(right->r_bp);

    if (left_mag != right_mag) {
        return left_mag > right_mag;
    }
    if (left->r_bp != right->r_bp) {
        return left->r_bp > right->r_bp;
    }
    if (strcmp(left->a, right->a) != 0) {
        return strcmp(left->a, right->a) < 0;
    }
    return strcmp(left->b, right->b) < 0;
}

StatusCode srch_rank(const Registry *reg, int k, CorrResult *out, int *count,
                     CliErr *err)
{
    char names[VAR_POOL][NAME_LEN];
    int total = 0;
    int left = 0;
    int right = 0;

    (void)err;
    *count = 0;
    total = reg_variables(reg, names, VAR_POOL);
    for (left = 0; left < total; left += 1) {
        for (right = left + 1; right < total; right += 1) {
            CorrResult entry;
            CliErr local;
            int spot = 0;
            int shift = 0;

            local.code = "UNKNOWN";
            if (srch_correlate(reg, names[left], names[right], &entry, &local) !=
                ST_OK) {
                continue;
            }
            while (spot < *count && !corr_before(&entry, &out[spot])) {
                spot += 1;
            }
            if (spot >= k) {
                continue;
            }
            if (*count < k) {
                for (shift = *count; shift > spot; shift -= 1) {
                    out[shift] = out[shift - 1];
                }
                out[spot] = entry;
                *count += 1;
            } else {
                for (shift = k - 1; shift > spot; shift -= 1) {
                    out[shift] = out[shift - 1];
                }
                out[spot] = entry;
            }
        }
    }
    return ST_OK;
}
