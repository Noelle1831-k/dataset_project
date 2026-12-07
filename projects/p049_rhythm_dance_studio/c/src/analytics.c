#include "app.h"

int median_value(int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    for (int index = 1; index < count; index += 1) {
        int key = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > key) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = key;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void print_stats(State *state) {
    int gross = 0;
    int sessions = 0;
    int students = 0;
    int quality_sum = 0;
    int booked = 0;
    int capacity = 0;
    int revenues[MAX_CLASSES];
    int revenue_count = 0;
    for (int index = 0; index < state->class_count; index += 1) {
        ClassRecord *record = &state->classes[index];
        gross += record->revenue;
        sessions += record->sessions;
        students += record->students;
        quality_sum += record->quality_sum;
        booked += booked_count(record);
        capacity += record->capacity;
        revenues[revenue_count] = record->revenue;
        revenue_count += 1;
    }
    int average = sessions > 0 ? quality_sum / sessions : 0;
    int utilization = capacity > 0 ? booked * 10000 / capacity : 0;
    int profit = gross - state->payroll;
    printf("STATS cash=%d instructors=%d classes=%d booked=%d\n",
           state->cash, state->instructor_count, state->class_count, booked);
    printf("TOTALS sessions=%d students=%d gross=%d payroll=%d profit=%d\n",
           sessions, students, gross, state->payroll, profit);
    printf("METRICS avg_quality=%d median_revenue=%d utilization=%d\n",
           average, median_value(revenues, revenue_count), utilization);
}
