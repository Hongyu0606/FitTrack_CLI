#include "data_io.h"
#include "fitness_calc.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

/* 建立資料夾 (跨平台處理) */
static void make_data_dir(void) {
#ifdef _WIN32
    _mkdir(DATA_DIR);
#else
    mkdir(DATA_DIR, 0755);
#endif
}

/* 檢查檔案是否存在 */
static int file_exists(const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }
    return 0;
}

/* 自動建立預設範例檔，避免首次執行找不到資料 */
void ensure_default_data_files(void) {
    make_data_dir();

    if (!file_exists(PROFILE_FILE)) {
        UserProfile default_profile = {
            "Alex Chen", 'M', 19, 175.0, 68.5, 1.55, 2200.0
        };
        save_profile(PROFILE_FILE, &default_profile);
    }

    if (!file_exists(WORKOUT_FILE)) {
        FILE *fp = fopen(WORKOUT_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "# date,exercise,weight_kg,reps,sets\n");
            fprintf(fp, "2026-12-18,Bench Press,60.0,8,4\n");
            fprintf(fp, "2026-12-18,Incline Dumbbell Press,20.0,10,3\n");
            fprintf(fp, "2026-12-19,Back Squat,80.0,6,4\n");
            fprintf(fp, "2026-12-19,Leg Press,120.0,10,3\n");
            fprintf(fp, "2026-12-20,Lat Pulldown,45.0,10,4\n");
            fprintf(fp, "2026-12-20,Seated Cable Row,40.0,12,3\n");
            fprintf(fp, "2026-12-21,Overhead Press,35.0,8,4\n");
            fprintf(fp, "2026-12-21,Lateral Raise,10.0,15,3\n");
            fprintf(fp, "2026-12-22,Deadlift,95.0,5,3\n");
            fprintf(fp, "2026-12-22,Barbell Curl,25.0,10,3\n");
            fprintf(fp, "2026-12-23,Bench Press,62.5,8,4\n");
            fprintf(fp, "2026-12-24,Back Squat,82.5,6,4\n");
            fclose(fp);
        }
    }

    if (!file_exists(MEAL_FILE)) {
        FILE *fp = fopen(MEAL_FILE, "w");
        if (fp != NULL) {
            fprintf(fp, "# date,meal_type,food_name,calories,protein_g\n");
            fprintf(fp, "2026-12-18,Breakfast,Oatmeal with Eggs,480.0,26.0\n");
            fprintf(fp, "2026-12-18,Lunch,Chicken Breast Bento,720.0,48.0\n");
            fprintf(fp, "2026-12-18,Dinner,Salmon Rice Bowl,850.0,42.0\n");
            fprintf(fp, "2026-12-19,Breakfast,Greek Yogurt and Banana,420.0,22.0\n");
            fprintf(fp, "2026-12-19,Lunch,Beef Noodle Soup,920.0,38.0\n");
            fprintf(fp, "2026-12-19,Dinner,Grilled Chicken Salad,650.0,44.0\n");
            fprintf(fp, "2026-12-20,Breakfast,Whole Wheat Toast and Milk,510.0,20.0\n");
            fprintf(fp, "2026-12-20,Lunch,Pork Chop Rice,1050.0,36.0\n");
            fprintf(fp, "2026-12-20,Dinner,Tofu Vegetable Hotpot,980.0,32.0\n");
            fprintf(fp, "2026-12-21,Breakfast,Protein Shake and Apple,380.0,30.0\n");
            fprintf(fp, "2026-12-21,Lunch,Turkey Sandwich,640.0,35.0\n");
            fprintf(fp, "2026-12-22,Lunch,Teriyaki Chicken Bowl,890.0,45.0\n");
            fprintf(fp, "2026-12-23,Dinner,Steak with Sweet Potato,1180.0,58.0\n");
            fprintf(fp, "2026-12-24,Lunch,Poke Bowl with Tuna,760.0,46.0\n");
            fclose(fp);
        }
    }
}

/* 讀取使用者個人資料 */
int load_profile(const char *filepath, UserProfile *profile) {
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL || profile == NULL) {
        return 0;
    }

    char line[256];
    int ok = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        int parsed = sscanf(line, "%49[^,],%c,%d,%lf,%lf,%lf,%lf",
                            profile->name,
                            &profile->gender,
                            &profile->age,
                            &profile->height_cm,
                            &profile->weight_kg,
                            &profile->activity_factor,
                            &profile->daily_goal_kcal);
        if (parsed == 7) {
            ok = 1;
            break;
        }
    }

    fclose(fp);
    return ok;
}

/* 儲存使用者個人資料 */
int save_profile(const char *filepath, const UserProfile *profile) {
    if (profile == NULL) {
        return 0;
    }
    make_data_dir();
    FILE *fp = fopen(filepath, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "# name,gender,age,height_cm,weight_kg,activity_factor,daily_goal_kcal\n");
    fprintf(fp, "%s,%c,%d,%.1f,%.1f,%.2f,%.1f\n",
            profile->name,
            profile->gender,
            profile->age,
            profile->height_cm,
            profile->weight_kg,
            profile->activity_factor,
            profile->daily_goal_kcal);

    fclose(fp);
    return 1;
}

/* 讀取重訓紀錄列表，回傳成功讀入的筆數 */
int load_workouts(const char *filepath, WorkoutRecord list[], int max_count) {
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        return 0;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), fp) != NULL && count < max_count) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        WorkoutRecord rec;
        int parsed = sscanf(line, "%11[^,],%49[^,],%lf,%d,%d",
                            rec.date,
                            rec.exercise,
                            &rec.weight_kg,
                            &rec.reps,
                            &rec.sets);
        if (parsed == 5) {
            list[count++] = rec;
        }
    }

    fclose(fp);
    return count;
}

/* 儲存全部重訓紀錄 */
int save_workouts(const char *filepath, const WorkoutRecord list[], int count) {
    make_data_dir();
    FILE *fp = fopen(filepath, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "# date,exercise,weight_kg,reps,sets\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%.1f,%d,%d\n",
                list[i].date,
                list[i].exercise,
                list[i].weight_kg,
                list[i].reps,
                list[i].sets);
    }

    fclose(fp);
    return 1;
}

/* 新增一筆重訓紀錄到陣列尾端 */
int add_workout(WorkoutRecord list[], int *count, int max_count, const WorkoutRecord *rec) {
    if (list == NULL || count == NULL || rec == NULL || *count >= max_count) {
        return 0;
    }
    list[*count] = *rec;
    (*count)++;
    return 1;
}

/* 刪除指定索引的重訓紀錄，並將後方元素往前移動 */
int delete_workout(WorkoutRecord list[], int *count, int index) {
    if (list == NULL || count == NULL || index < 0 || index >= *count) {
        return 0;
    }
    for (int i = index; i < (*count) - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
    return 1;
}

/* 依日期搜尋重訓紀錄，將符合的索引存入 matched_indices */
int search_workouts_by_date(const WorkoutRecord list[], int count,
                            const char *date, int matched_indices[], int max_matches) {
    int found = 0;
    for (int i = 0; i < count && found < max_matches; i++) {
        if (strcmp(list[i].date, date) == 0) {
            matched_indices[found++] = i;
        }
    }
    return found;
}

/* 讀取飲食紀錄列表，回傳成功讀入的筆數 */
int load_meals(const char *filepath, MealRecord list[], int max_count) {
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        return 0;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), fp) != NULL && count < max_count) {
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        MealRecord rec;
        int parsed = sscanf(line, "%11[^,],%19[^,],%49[^,],%lf,%lf",
                            rec.date,
                            rec.meal_type,
                            rec.food_name,
                            &rec.calories,
                            &rec.protein_g);
        if (parsed == 5) {
            list[count++] = rec;
        }
    }

    fclose(fp);
    return count;
}

/* 儲存全部飲食紀錄 */
int save_meals(const char *filepath, const MealRecord list[], int count) {
    make_data_dir();
    FILE *fp = fopen(filepath, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "# date,meal_type,food_name,calories,protein_g\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%s,%.1f,%.1f\n",
                list[i].date,
                list[i].meal_type,
                list[i].food_name,
                list[i].calories,
                list[i].protein_g);
    }

    fclose(fp);
    return 1;
}

/* 新增一筆飲食紀錄 */
int add_meal(MealRecord list[], int *count, int max_count, const MealRecord *rec) {
    if (list == NULL || count == NULL || rec == NULL || *count >= max_count) {
        return 0;
    }
    list[*count] = *rec;
    (*count)++;
    return 1;
}

/* 刪除指定索引的飲食紀錄 */
int delete_meal(MealRecord list[], int *count, int index) {
    if (list == NULL || count == NULL || index < 0 || index >= *count) {
        return 0;
    }
    for (int i = index; i < (*count) - 1; i++) {
        list[i] = list[i + 1];
    }
    (*count)--;
    return 1;
}

/* 依日期搜尋飲食紀錄 */
int search_meals_by_date(const MealRecord list[], int count,
                         const char *date, int matched_indices[], int max_matches) {
    int found = 0;
    for (int i = 0; i < count && found < max_matches; i++) {
        if (strcmp(list[i].date, date) == 0) {
            matched_indices[found++] = i;
        }
    }
    return found;
}

/* 匯出完整統計週報到 summary.txt */
int export_summary_report(const char *filepath,
                          const UserProfile *profile,
                          const WorkoutRecord workouts[], int workout_count,
                          const MealRecord meals[], int meal_count) {
    make_data_dir();
    FILE *fp = fopen(filepath, "w");
    if (fp == NULL || profile == NULL) {
        return 0;
    }

    double bmi = calc_bmi(profile->weight_kg, profile->height_cm);
    double bmr = calc_bmr(profile);
    double tdee = calc_tdee(profile);

    DailySummary days[MAX_DAYS];
    int day_count = build_daily_summaries(meals, meal_count, days, MAX_DAYS);

    double daily_cals[MAX_DAYS];
    for (int i = 0; i < day_count; i++) {
        daily_cals[i] = days[i].total_calories;
    }
    double mean_cal = calc_mean(daily_cals, day_count);
    double std_cal = calc_std_dev(daily_cals, day_count);

    /* 找出最高預估 1RM 與總訓練量 */
    double total_volume = 0.0;
    double best_1rm = 0.0;
    int best_idx = -1;
    for (int i = 0; i < workout_count; i++) {
        total_volume += calc_workout_volume(&workouts[i]);
        double est = calc_epley_1rm(workouts[i].weight_kg, workouts[i].reps);
        if (est > best_1rm) {
            best_1rm = est;
            best_idx = i;
        }
    }

    fprintf(fp, "====================================================\n");
    fprintf(fp, "          FitTrack CLI - Weekly Summary Report      \n");
    fprintf(fp, "====================================================\n\n");

    fprintf(fp, "[User Profile]\n");
    fprintf(fp, "  Name           : %s (%c, %d yrs)\n", profile->name, profile->gender, profile->age);
    fprintf(fp, "  Height / Weight: %.1f cm / %.1f kg\n", profile->height_cm, profile->weight_kg);
    fprintf(fp, "  BMI            : %.2f (%s)\n", bmi, get_bmi_category(bmi));
    fprintf(fp, "  BMR / TDEE     : %.0f kcal / %.0f kcal\n", bmr, tdee);
    fprintf(fp, "  Daily Goal     : %.0f kcal\n\n", profile->daily_goal_kcal);

    fprintf(fp, "[Workout Summary]\n");
    fprintf(fp, "  Total Sessions : %d records\n", workout_count);
    fprintf(fp, "  Total Volume   : %.1f kg\n", total_volume);
    if (best_idx >= 0) {
        fprintf(fp, "  Best Est. 1RM  : %.1f kg (%s on %s)\n\n",
                best_1rm, workouts[best_idx].exercise, workouts[best_idx].date);
    } else {
        fprintf(fp, "  Best Est. 1RM  : N/A\n\n");
    }

    fprintf(fp, "[Nutrition Summary]\n");
    fprintf(fp, "  Total Meals    : %d records across %d days\n", meal_count, day_count);
    fprintf(fp, "  Daily Mean     : %.1f kcal\n", mean_cal);
    fprintf(fp, "  Daily Std Dev  : %.1f kcal\n\n", std_cal);

    fprintf(fp, "[Daily Calorie Breakdown]\n");
    fprintf(fp, "  %-12s | %10s | %10s | %s\n", "Date", "Calories", "Protein(g)", "Status");
    fprintf(fp, "  -------------+------------+------------+---------\n");
    for (int i = 0; i < day_count; i++) {
        const char *status = (days[i].total_calories <= profile->daily_goal_kcal)
                           ? "ON GOAL" : "OVER GOAL";
        fprintf(fp, "  %-12s | %10.1f | %10.1f | %s\n",
                days[i].date, days[i].total_calories, days[i].total_protein, status);
    }

    fprintf(fp, "\n====================================================\n");
    fclose(fp);
    return 1;
}
