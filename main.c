#include <stdio.h>
#include <string.h>

#include "common.h"
#include "fitness_calc.h"
#include "data_io.h"
#include "ui_helper.h"

/* 印出使用者健康指標 (BMI / BMR / TDEE) */
static void show_profile_summary(const UserProfile *profile) {
    double bmi = calc_bmi(profile->weight_kg, profile->height_cm);
    double bmr = calc_bmr(profile);
    double tdee = calc_tdee(profile);
    const char *bmi_cat = get_bmi_category(bmi);

    printf("Name            : %s\n", profile->name);
    printf("Gender / Age    : %c / %d yrs\n", profile->gender, profile->age);
    printf("Height / Weight : %.1f cm / %.1f kg\n", profile->height_cm, profile->weight_kg);
    printf("Activity Factor : %.2f\n", profile->activity_factor);
    printf("Daily Goal      : %.0f kcal\n", profile->daily_goal_kcal);
    ui_print_divider();

    printf("BMI             : ");
    if (bmi >= 18.5 && bmi < 24.0) {
        ui_set_color(UI_COLOR_GREEN);
    } else if (bmi < 18.5 || bmi < 27.0) {
        ui_set_color(UI_COLOR_YELLOW);
    } else {
        ui_set_color(UI_COLOR_RED);
    }
    printf("%.2f (%s)\n", bmi, bmi_cat);
    ui_reset_color();

    printf("BMR (Basal)     : %.0f kcal/day\n", bmr);
    printf("TDEE (Maint.)   : %.0f kcal/day\n", tdee);
}

/* 功能 1：檢視或更新使用者基本資料 */
static void handle_profile_menu(UserProfile *profile) {
    ui_print_banner("1. User Profile & Health Metrics");
    show_profile_summary(profile);

    printf("\n1) Update Profile   0) Back to Main Menu\n");
    int sub = ui_read_int_range("Select option: ", 0, 1);
    if (sub == 1) {
        ui_read_text("Enter Name (no commas): ", profile->name, MAX_NAME_LEN);
        profile->gender = ui_read_gender("Enter Gender (M/F): ");
        profile->age = ui_read_int_range("Enter Age (10-100): ", 10, 100);
        profile->height_cm = ui_read_double_range("Enter Height in cm (100-230): ", 100.0, 230.0);
        profile->weight_kg = ui_read_double_range("Enter Weight in kg (30-250): ", 30.0, 250.0);

        printf("\nActivity Level Guide:\n");
        printf("  1.20 = Sedentary | 1.37 = Light | 1.55 = Moderate | 1.72 = Active | 1.90 = Athlete\n");
        profile->activity_factor = ui_read_double_range("Enter Activity Factor (1.2-1.9): ", 1.2, 1.9);

        double recommended_tdee = calc_tdee(profile);
        printf("Suggested TDEE is %.0f kcal.\n", recommended_tdee);
        profile->daily_goal_kcal = ui_read_double_range("Enter Daily Calorie Goal (1000-6000): ", 1000.0, 6000.0);

        if (save_profile(PROFILE_FILE, profile)) {
            ui_set_color(UI_COLOR_GREEN);
            printf("\nProfile updated and saved to %s!\n", PROFILE_FILE);
            ui_reset_color();
            ui_play_beep(1);
        } else {
            ui_set_color(UI_COLOR_RED);
            printf("\nError: Failed to save profile.\n");
            ui_reset_color();
        }
    }
    ui_pause();
}

/* 印出重訓紀錄表格 */
static void print_workout_table(const WorkoutRecord list[], const int indices[], int count) {
    if (count <= 0) {
        printf("No workout records found.\n");
        return;
    }
    printf("%-4s %-12s %-22s %8s %5s %5s %8s %9s\n",
           "ID", "Date", "Exercise", "Wt(kg)", "Reps", "Sets", "Est.1RM", "Volume");
    ui_print_divider();

    for (int i = 0; i < count; i++) {
        int idx = (indices != NULL) ? indices[i] : i;
        const WorkoutRecord *w = &list[idx];
        double est_1rm = calc_epley_1rm(w->weight_kg, w->reps);
        double volume = calc_workout_volume(w);
        printf("%-4d %-12s %-22s %8.1f %5d %5d %8.1f %9.1f\n",
               idx + 1, w->date, w->exercise, w->weight_kg,
               w->reps, w->sets, est_1rm, volume);
    }
}

/* 功能 2：重訓紀錄管理 (列出 / 新增 / 刪除 / 依日期查詢) */
static void handle_workout_menu(WorkoutRecord workouts[], int *workout_count) {
    int sub = 0;
    do {
        ui_print_banner("2. Workout Log Manager");
        printf("Total Workout Records: %d / %d\n\n", *workout_count, MAX_WORKOUTS);
        printf("  1. List All Workouts (with Epley 1RM & Volume)\n");
        printf("  2. Add New Workout\n");
        printf("  3. Delete Workout by ID\n");
        printf("  4. Search Workouts by Date\n");
        printf("  0. Back to Main Menu\n\n");

        sub = ui_read_int_range("Select option (0-4): ", 0, 4);

        switch (sub) {
            case 1:
                printf("\n");
                print_workout_table(workouts, NULL, *workout_count);
                ui_pause();
                break;

            case 2: {
                if (*workout_count >= MAX_WORKOUTS) {
                    ui_set_color(UI_COLOR_RED);
                    printf("Workout list is full!\n");
                    ui_reset_color();
                    ui_pause();
                    break;
                }
                WorkoutRecord rec;
                ui_read_date("Date (YYYY-MM-DD): ", rec.date, DATE_LEN);
                ui_read_text("Exercise Name (e.g., Bench Press): ", rec.exercise, MAX_NAME_LEN);
                rec.weight_kg = ui_read_double_range("Weight in kg (1-500): ", 1.0, 500.0);
                rec.reps = ui_read_int_range("Reps per set (1-100): ", 1, 100);
                rec.sets = ui_read_int_range("Number of sets (1-30): ", 1, 30);

                if (add_workout(workouts, workout_count, MAX_WORKOUTS, &rec)) {
                    save_workouts(WORKOUT_FILE, workouts, *workout_count);
                    ui_set_color(UI_COLOR_GREEN);
                    printf("\nAdded! Est. 1RM = %.1f kg | Total Volume = %.1f kg\n",
                           calc_epley_1rm(rec.weight_kg, rec.reps),
                           calc_workout_volume(&rec));
                    ui_reset_color();
                    ui_play_beep(1);
                }
                ui_pause();
                break;
            }

            case 3: {
                if (*workout_count == 0) {
                    printf("No records to delete.\n");
                    ui_pause();
                    break;
                }
                printf("\n");
                print_workout_table(workouts, NULL, *workout_count);
                int id = ui_read_int_range("\nEnter ID to delete (0 to cancel): ", 0, *workout_count);
                if (id > 0) {
                    if (delete_workout(workouts, workout_count, id - 1)) {
                        save_workouts(WORKOUT_FILE, workouts, *workout_count);
                        ui_set_color(UI_COLOR_YELLOW);
                        printf("Record #%d deleted and file updated.\n", id);
                        ui_reset_color();
                    }
                }
                ui_pause();
                break;
            }

            case 4: {
                char query_date[DATE_LEN];
                int matched[MAX_WORKOUTS];
                ui_read_date("Enter Date to Search (YYYY-MM-DD): ", query_date, DATE_LEN);
                int found = search_workouts_by_date(workouts, *workout_count,
                                                    query_date, matched, MAX_WORKOUTS);
                printf("\nFound %d workout record(s) on %s:\n", found, query_date);
                print_workout_table(workouts, matched, found);
                ui_pause();
                break;
            }

            case 0:
            default:
                break;
        }
    } while (sub != 0);
}

/* 印出飲食紀錄表格 */
static void print_meal_table(const MealRecord list[], const int indices[], int count) {
    if (count <= 0) {
        printf("No meal records found.\n");
        return;
    }
    printf("%-4s %-12s %-11s %-24s %8s %8s\n",
           "ID", "Date", "Meal", "Food", "Kcal", "Prot(g)");
    ui_print_divider();

    double total_kcal = 0.0;
    double total_prot = 0.0;
    for (int i = 0; i < count; i++) {
        int idx = (indices != NULL) ? indices[i] : i;
        const MealRecord *m = &list[idx];
        printf("%-4d %-12s %-11s %-24s %8.1f %8.1f\n",
               idx + 1, m->date, m->meal_type, m->food_name,
               m->calories, m->protein_g);
        total_kcal += m->calories;
        total_prot += m->protein_g;
    }
    ui_print_divider();
    printf("Subtotal (%d items): %.1f kcal | %.1f g protein\n", count, total_kcal, total_prot);
}

/* 功能 3：飲食與熱量紀錄管理 */
static void handle_meal_menu(MealRecord meals[], int *meal_count, const UserProfile *profile) {
    int sub = 0;
    do {
        ui_print_banner("3. Meal & Calorie Tracker");
        printf("Total Meal Records: %d / %d | Daily Goal: %.0f kcal\n\n",
               *meal_count, MAX_MEALS, profile->daily_goal_kcal);
        printf("  1. List All Meals\n");
        printf("  2. Add New Meal\n");
        printf("  3. Delete Meal by ID\n");
        printf("  4. Search Meals by Date (Check Daily Goal)\n");
        printf("  0. Back to Main Menu\n\n");

        sub = ui_read_int_range("Select option (0-4): ", 0, 4);

        switch (sub) {
            case 1:
                printf("\n");
                print_meal_table(meals, NULL, *meal_count);
                ui_pause();
                break;

            case 2: {
                if (*meal_count >= MAX_MEALS) {
                    ui_set_color(UI_COLOR_RED);
                    printf("Meal list is full!\n");
                    ui_reset_color();
                    ui_pause();
                    break;
                }
                MealRecord rec;
                ui_read_date("Date (YYYY-MM-DD): ", rec.date, DATE_LEN);
                ui_read_text("Meal Type (Breakfast/Lunch/Dinner/Snack): ", rec.meal_type, MEAL_TYPE_LEN);
                ui_read_text("Food Name: ", rec.food_name, MAX_NAME_LEN);
                rec.calories = ui_read_double_range("Calories in kcal (1-5000): ", 1.0, 5000.0);
                rec.protein_g = ui_read_double_range("Protein in grams (0-300): ", 0.0, 300.0);

                if (add_meal(meals, meal_count, MAX_MEALS, &rec)) {
                    save_meals(MEAL_FILE, meals, *meal_count);

                    /* 檢查當天累積熱量是否超標 */
                    int matched[MAX_MEALS];
                    int found = search_meals_by_date(meals, *meal_count, rec.date, matched, MAX_MEALS);
                    double day_kcal = 0.0;
                    for (int i = 0; i < found; i++) {
                        day_kcal += meals[matched[i]].calories;
                    }

                    if (day_kcal <= profile->daily_goal_kcal) {
                        ui_set_color(UI_COLOR_GREEN);
                        printf("\nMeal saved! %s total: %.1f / %.0f kcal (ON GOAL)\n",
                               rec.date, day_kcal, profile->daily_goal_kcal);
                        ui_reset_color();
                        ui_play_beep(1);
                    } else {
                        ui_set_color(UI_COLOR_RED);
                        printf("\nMeal saved! %s total: %.1f / %.0f kcal (OVER GOAL!)\n",
                               rec.date, day_kcal, profile->daily_goal_kcal);
                        ui_reset_color();
                        ui_play_beep(0);
                    }
                }
                ui_pause();
                break;
            }

            case 3: {
                if (*meal_count == 0) {
                    printf("No records to delete.\n");
                    ui_pause();
                    break;
                }
                printf("\n");
                print_meal_table(meals, NULL, *meal_count);
                int id = ui_read_int_range("\nEnter ID to delete (0 to cancel): ", 0, *meal_count);
                if (id > 0) {
                    if (delete_meal(meals, meal_count, id - 1)) {
                        save_meals(MEAL_FILE, meals, *meal_count);
                        ui_set_color(UI_COLOR_YELLOW);
                        printf("Meal #%d deleted and file updated.\n", id);
                        ui_reset_color();
                    }
                }
                ui_pause();
                break;
            }

            case 4: {
                char query_date[DATE_LEN];
                int matched[MAX_MEALS];
                ui_read_date("Enter Date to Search (YYYY-MM-DD): ", query_date, DATE_LEN);
                int found = search_meals_by_date(meals, *meal_count,
                                                 query_date, matched, MAX_MEALS);
                printf("\nFound %d meal record(s) on %s:\n", found, query_date);
                print_meal_table(meals, matched, found);
                ui_pause();
                break;
            }

            case 0:
            default:
                break;
        }
    } while (sub != 0);
}

/* 功能 4：統計分析、標準差與 ASCII 熱量長條圖 */
static void handle_analytics(const UserProfile *profile,
                             const WorkoutRecord workouts[], int workout_count,
                             const MealRecord meals[], int meal_count) {
    ui_print_banner("4. Fitness Analytics & Calorie Bar Chart");

    DailySummary days[MAX_DAYS];
    int day_count = build_daily_summaries(meals, meal_count, days, MAX_DAYS);

    double daily_cals[MAX_DAYS];
    for (int i = 0; i < day_count; i++) {
        daily_cals[i] = days[i].total_calories;
    }

    double mean_cal = calc_mean(daily_cals, day_count);
    double std_cal = calc_std_dev(daily_cals, day_count);

    /* 找出最高預估 1RM */
    double best_1rm = 0.0;
    int best_idx = -1;
    double total_volume = 0.0;
    for (int i = 0; i < workout_count; i++) {
        total_volume += calc_workout_volume(&workouts[i]);
        double est = calc_epley_1rm(workouts[i].weight_kg, workouts[i].reps);
        if (est > best_1rm) {
            best_1rm = est;
            best_idx = i;
        }
    }

    printf("[Nutrition Statistics (%d tracked days)]\n", day_count);
    printf("  Daily Calorie Mean    : %.1f kcal\n", mean_cal);
    printf("  Daily Calorie Std Dev : %.1f kcal\n", std_cal);
    printf("  Daily Goal Target     : %.0f kcal\n\n", profile->daily_goal_kcal);

    printf("[Strength Statistics (%d workout logs)]\n", workout_count);
    printf("  Total Training Volume : %.1f kg\n", total_volume);
    if (best_idx >= 0) {
        printf("  Highest Est. 1RM      : %.1f kg (%s on %s)\n",
               best_1rm, workouts[best_idx].exercise, workouts[best_idx].date);
    } else {
        printf("  Highest Est. 1RM      : N/A\n");
    }

    /* 印出彩色 ASCII 長條圖 */
    ui_print_calorie_bar_chart(days, day_count, profile->daily_goal_kcal);

    if (day_count > 0 && mean_cal <= profile->daily_goal_kcal) {
        ui_set_color(UI_COLOR_GREEN);
        printf("Great job! Your average daily intake is within your goal.\n");
        ui_reset_color();
        ui_play_beep(1);
    } else if (day_count > 0) {
        ui_set_color(UI_COLOR_YELLOW);
        printf("Heads up! Your average daily intake exceeds your goal by %.1f kcal.\n",
               mean_cal - profile->daily_goal_kcal);
        ui_reset_color();
    }

    ui_pause();
}

/* 功能 5：匯出統計週報 summary.txt */
static void handle_export_report(const UserProfile *profile,
                                 const WorkoutRecord workouts[], int workout_count,
                                 const MealRecord meals[], int meal_count) {
    ui_print_banner("5. Export Weekly Summary Report");
    ui_loading_animation("Generating summary report");

    if (export_summary_report(SUMMARY_FILE, profile, workouts, workout_count, meals, meal_count)) {
        ui_set_color(UI_COLOR_GREEN);
        printf("Report successfully exported to: %s\n", SUMMARY_FILE);
        ui_reset_color();
        ui_play_beep(1);
    } else {
        ui_set_color(UI_COLOR_RED);
        printf("Error: Could not write report to %s\n", SUMMARY_FILE);
        ui_reset_color();
        ui_play_beep(0);
    }
    ui_pause();
}

int main(void) {
    UserProfile profile;
    WorkoutRecord workouts[MAX_WORKOUTS];
    MealRecord meals[MAX_MEALS];
    int workout_count = 0;
    int meal_count = 0;
    int choice = 0;

    /* 1. 初始化終端機 UTF-8 與載入動畫 */
    ui_init_console();
    ui_print_banner("FitTrack CLI - Smart Fitness & Nutrition Manager");
    ui_loading_animation("Loading local data files");

    /* 2. 確保 data/ 預設檔案存在並讀取資料 */
    ensure_default_data_files();
    if (!load_profile(PROFILE_FILE, &profile)) {
        UserProfile fallback = {"Alex Chen", 'M', 19, 175.0, 68.5, 1.55, 2200.0};
        profile = fallback;
    }
    workout_count = load_workouts(WORKOUT_FILE, workouts, MAX_WORKOUTS);
    meal_count = load_meals(MEAL_FILE, meals, MAX_MEALS);

    /* 3. 主選單迴圈 (do-while 搭配 switch) */
    do {
        ui_print_banner("FitTrack CLI - Main Menu");
        printf("User: %s | BMI: %.2f (%s) | Workouts: %d | Meals: %d\n",
               profile.name,
               calc_bmi(profile.weight_kg, profile.height_cm),
               get_bmi_category(calc_bmi(profile.weight_kg, profile.height_cm)),
               workout_count,
               meal_count);
        ui_print_divider();
        printf("  1. User Profile & Health Metrics (BMI / BMR / TDEE)\n");
        printf("  2. Workout Log Manager (Add / List / Delete / Search / 1RM)\n");
        printf("  3. Meal & Calorie Tracker (Add / List / Delete / Search)\n");
        printf("  4. Analytics & ASCII Calorie Bar Chart (Mean / Std Dev)\n");
        printf("  5. Export Weekly Summary Report (data/summary.txt)\n");
        printf("  0. Save & Exit\n");
        ui_print_divider();

        choice = ui_read_int_range("Enter your choice (0-5): ", 0, 5);

        switch (choice) {
            case 1:
                handle_profile_menu(&profile);
                break;
            case 2:
                handle_workout_menu(workouts, &workout_count);
                break;
            case 3:
                handle_meal_menu(meals, &meal_count, &profile);
                break;
            case 4:
                handle_analytics(&profile, workouts, workout_count, meals, meal_count);
                break;
            case 5:
                handle_export_report(&profile, workouts, workout_count, meals, meal_count);
                break;
            case 0:
                save_profile(PROFILE_FILE, &profile);
                save_workouts(WORKOUT_FILE, workouts, workout_count);
                save_meals(MEAL_FILE, meals, meal_count);
                ui_set_color(UI_COLOR_CYAN);
                printf("\nAll data saved. Stay strong and see you next time!\n");
                ui_reset_color();
                break;
            default:
                break;
        }
    } while (choice != 0);

    return 0;
}
