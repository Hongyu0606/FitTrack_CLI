#ifndef UI_HELPER_H
#define UI_HELPER_H

#include "common.h"

/* 終端機彩色分級代碼 */
typedef enum {
    UI_COLOR_DEFAULT = 0,
    UI_COLOR_GREEN   = 1, /* 正常 / 達標 */
    UI_COLOR_YELLOW  = 2, /* 提醒 / 接近上限 */
    UI_COLOR_RED     = 3, /* 超標 / 警告 / 錯誤 */
    UI_COLOR_CYAN    = 4  /* 標題 / 系統資訊 */
} UiColor;

/* 初始化終端機 (Windows 下啟用 UTF-8 輸出) */
void ui_init_console(void);

/* 設定與還原終端機文字顏色 */
void ui_set_color(UiColor color);
void ui_reset_color(void);

/* 達標或超標提示音 (Windows 使用 Beep) */
void ui_play_beep(int is_success);

/* 簡易載入動畫 (Windows 使用 Sleep) */
void ui_loading_animation(const char *message);

/* 印出標題橫幅與分隔線 */
void ui_print_banner(const char *title);
void ui_print_divider(void);

/* 印出每日熱量 ASCII 長條圖 (含彩色分級) */
void ui_print_calorie_bar_chart(const DailySummary summaries[], int day_count, double goal_kcal);

/* 安全輸入防呆函式 (使用 fgets 避免 scanf 殘留緩衝區造成無窮迴圈) */
int ui_read_int_range(const char *prompt, int min_val, int max_val);
double ui_read_double_range(const char *prompt, double min_val, double max_val);
void ui_read_text(const char *prompt, char *buffer, int max_len);
void ui_read_date(const char *prompt, char *date_buf, int buf_size);
char ui_read_gender(const char *prompt);
void ui_pause(void);

#endif /* UI_HELPER_H */
