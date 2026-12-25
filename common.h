#ifndef COMMON_H
#define COMMON_H

/* 讓 MSVC 編譯標準 C 的 fopen / sscanf 時不會跳出安全性警告 */
#ifdef _MSC_VER
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#endif

/* 陣列大小與字串長度常數 */
#define MAX_WORKOUTS 200
#define MAX_MEALS    200
#define MAX_DAYS     60
#define MAX_NAME_LEN 50
#define DATE_LEN     12   /* 格式: YYYY-MM-DD + '\0' */
#define MEAL_TYPE_LEN 20

/* 資料檔案相對路徑 */
#define DATA_DIR      "data"
#define PROFILE_FILE  "data/profile.txt"
#define WORKOUT_FILE  "data/workouts.txt"
#define MEAL_FILE     "data/meals.txt"
#define SUMMARY_FILE  "data/summary.txt"

/* 1. 使用者基本資料結構 */
typedef struct {
    char name[MAX_NAME_LEN];
    char gender;            /* 'M' 或 'F' */
    int age;                /* 年齡 (歲) */
    double height_cm;       /* 身高 (公分) */
    double weight_kg;       /* 體重 (公斤) */
    double activity_factor; /* 活動係數 (1.2 ~ 1.9) */
    double daily_goal_kcal; /* 每日目標攝取熱量 (大卡) */
} UserProfile;

/* 2. 重訓紀錄結構 */
typedef struct {
    char date[DATE_LEN];        /* 日期 YYYY-MM-DD */
    char exercise[MAX_NAME_LEN];/* 動作名稱，如 Bench Press */
    double weight_kg;           /* 重量 (公斤) */
    int reps;                   /* 每組次數 */
    int sets;                   /* 組數 */
} WorkoutRecord;

/* 3. 飲食紀錄結構 */
typedef struct {
    char date[DATE_LEN];         /* 日期 YYYY-MM-DD */
    char meal_type[MEAL_TYPE_LEN];/* 餐別，如 Breakfast, Lunch, Dinner, Snack */
    char food_name[MAX_NAME_LEN];/* 食物名稱 */
    double calories;             /* 熱量 (kcal) */
    double protein_g;            /* 蛋白質 (g) */
} MealRecord;

/* 每日熱量彙總結構 (供統計與長條圖使用) */
typedef struct {
    char date[DATE_LEN];
    double total_calories;
    double total_protein;
} DailySummary;

#endif /* COMMON_H */
