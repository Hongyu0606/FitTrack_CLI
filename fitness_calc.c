#include "fitness_calc.h"
#include <math.h>
#include <string.h>

/* 計算 BMI：體重(kg) / 身高(m)^2 */
double calc_bmi(double weight_kg, double height_cm) {
    if (height_cm <= 0.0 || weight_kg <= 0.0) {
        return 0.0;
    }
    double height_m = height_cm / 100.0;
    return weight_kg / pow(height_m, 2.0);
}

/* 回傳 BMI 健康分級 */
const char *get_bmi_category(double bmi) {
    if (bmi < 18.5) {
        return "Underweight";
    } else if (bmi < 24.0) {
        return "Normal";
    } else if (bmi < 27.0) {
        return "Overweight";
    } else {
        return "Obese";
    }
}

/* 計算 BMR (Mifflin-St Jeor 公式) */
double calc_bmr(const UserProfile *profile) {
    if (profile == NULL) {
        return 0.0;
    }
    double base = 10.0 * profile->weight_kg
                + 6.25 * profile->height_cm
                - 5.0 * profile->age;

    if (profile->gender == 'M' || profile->gender == 'm') {
        return round(base + 5.0);
    } else {
        return round(base - 161.0);
    }
}

/* 計算 TDEE = BMR * 活動係數 */
double calc_tdee(const UserProfile *profile) {
    if (profile == NULL) {
        return 0.0;
    }
    double bmr = calc_bmr(profile);
    return round(bmr * profile->activity_factor);
}

/* Epley 公式預估 1RM */
double calc_epley_1rm(double weight_kg, int reps) {
    if (weight_kg <= 0.0 || reps <= 0) {
        return 0.0;
    }
    if (reps == 1) {
        return weight_kg;
    }
    double est = weight_kg * (1.0 + (double)reps / 30.0);
    /* 四捨五入到小數點後一位 */
    return round(est * 10.0) / 10.0;
}

/* 計算單筆重訓總訓練量 */
double calc_workout_volume(const WorkoutRecord *record) {
    if (record == NULL) {
        return 0.0;
    }
    return record->weight_kg * record->reps * record->sets;
}

/* 計算平均值 */
double calc_mean(const double values[], int count) {
    if (values == NULL || count <= 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return sum / count;
}

/* 計算母體標準差 (使用 pow 與 sqrt) */
double calc_std_dev(const double values[], int count) {
    if (values == NULL || count <= 0) {
        return 0.0;
    }
    double mean = calc_mean(values, count);
    double sum_sq_diff = 0.0;

    for (int i = 0; i < count; i++) {
        sum_sq_diff += pow(values[i] - mean, 2.0);
    }
    return sqrt(sum_sq_diff / count);
}

/* 依日期彙總每日熱量與蛋白質，並使用簡單氣泡排序由舊到新排列 */
int build_daily_summaries(const MealRecord meals[], int meal_count,
                          DailySummary summaries[], int max_days) {
    int day_count = 0;

    for (int i = 0; i < meal_count; i++) {
        int found_index = -1;
        for (int j = 0; j < day_count; j++) {
            if (strcmp(summaries[j].date, meals[i].date) == 0) {
                found_index = j;
                break;
            }
        }

        if (found_index >= 0) {
            summaries[found_index].total_calories += meals[i].calories;
            summaries[found_index].total_protein += meals[i].protein_g;
        } else if (day_count < max_days) {
            strncpy(summaries[day_count].date, meals[i].date, DATE_LEN - 1);
            summaries[day_count].date[DATE_LEN - 1] = '\0';
            summaries[day_count].total_calories = meals[i].calories;
            summaries[day_count].total_protein = meals[i].protein_g;
            day_count++;
        }
    }

    /* 依日期字串由小到大排序 (YYYY-MM-DD 格式可直接用 strcmp 比較) */
    for (int i = 0; i < day_count - 1; i++) {
        for (int j = 0; j < day_count - 1 - i; j++) {
            if (strcmp(summaries[j].date, summaries[j + 1].date) > 0) {
                DailySummary temp = summaries[j];
                summaries[j] = summaries[j + 1];
                summaries[j + 1] = temp;
            }
        }
    }

    return day_count;
}
