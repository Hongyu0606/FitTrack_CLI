#ifndef FITNESS_CALC_H
#define FITNESS_CALC_H

#include "common.h"

/* 計算 BMI = weight(kg) / (height(m)^2)，使用 pow() */
double calc_bmi(double weight_kg, double height_cm);

/* 根據 BMI 數值回傳英文健康分級字串 */
const char *get_bmi_category(double bmi);

/* 計算基礎代謝率 BMR (Mifflin-St Jeor 公式)，使用 round() */
double calc_bmr(const UserProfile *profile);

/* 計算每日總消耗熱量 TDEE = BMR * activity_factor，使用 round() */
double calc_tdee(const UserProfile *profile);

/* 使用 Epley 公式預估單次最大重量 1RM = weight * (1 + reps / 30.0) */
double calc_epley_1rm(double weight_kg, int reps);

/* 計算單筆訓練總容量 (重量 * 次數 * 組數) */
double calc_workout_volume(const WorkoutRecord *record);

/* 計算數值陣列的平均值 */
double calc_mean(const double values[], int count);

/* 計算數值陣列的標準差，使用 pow() 與 sqrt() */
double calc_std_dev(const double values[], int count);

/* 將所有飲食紀錄依日期加總，回傳不重複天數 (依日期由舊到新排序) */
int build_daily_summaries(const MealRecord meals[], int meal_count,
                          DailySummary summaries[], int max_days);

#endif /* FITNESS_CALC_H */
