#ifndef DATA_IO_H
#define DATA_IO_H

#include "common.h"

/* 確保 data/ 資料夾存在，若預設檔案不存在則自動建立範例資料 */
void ensure_default_data_files(void);

/* 讀寫使用者基本資料 (data/profile.txt) */
int load_profile(const char *filepath, UserProfile *profile);
int save_profile(const char *filepath, const UserProfile *profile);

/* 讀寫重訓紀錄 (data/workouts.txt) */
int load_workouts(const char *filepath, WorkoutRecord list[], int max_count);
int save_workouts(const char *filepath, const WorkoutRecord list[], int count);

/* 新增、刪除與依日期查詢重訓紀錄 (展示陣列與指標操作) */
int add_workout(WorkoutRecord list[], int *count, int max_count, const WorkoutRecord *rec);
int delete_workout(WorkoutRecord list[], int *count, int index);
int search_workouts_by_date(const WorkoutRecord list[], int count,
                            const char *date, int matched_indices[], int max_matches);

/* 讀寫飲食紀錄 (data/meals.txt) */
int load_meals(const char *filepath, MealRecord list[], int max_count);
int save_meals(const char *filepath, const MealRecord list[], int count);

/* 新增、刪除與依日期查詢飲食紀錄 */
int add_meal(MealRecord list[], int *count, int max_count, const MealRecord *rec);
int delete_meal(MealRecord list[], int *count, int index);
int search_meals_by_date(const MealRecord list[], int count,
                         const char *date, int matched_indices[], int max_matches);

/* 匯出統計週報到 data/summary.txt */
int export_summary_report(const char *filepath,
                          const UserProfile *profile,
                          const WorkoutRecord workouts[], int workout_count,
                          const MealRecord meals[], int meal_count);

#endif /* DATA_IO_H */
