#include "ui_helper.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

/* 初始化終端機為 UTF-8 (僅在 Windows 呼叫 Win32 API) */
void ui_init_console(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

/* 設定終端機文字顏色 */
void ui_set_color(UiColor color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    switch (color) {
        case UI_COLOR_GREEN:
            attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case UI_COLOR_YELLOW:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case UI_COLOR_RED:
            attr = FOREGROUND_RED | FOREGROUND_INTENSITY;
            break;
        case UI_COLOR_CYAN:
            attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            break;
        case UI_COLOR_DEFAULT:
        default:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
            break;
    }
    SetConsoleTextAttribute(hConsole, attr);
#else
    /* macOS / Linux 使用標準 ANSI 色碼 */
    switch (color) {
        case UI_COLOR_GREEN:   printf("\033[1;32m"); break;
        case UI_COLOR_YELLOW:  printf("\033[1;33m"); break;
        case UI_COLOR_RED:     printf("\033[1;31m"); break;
        case UI_COLOR_CYAN:    printf("\033[1;36m"); break;
        case UI_COLOR_DEFAULT:
        default:               printf("\033[0m");    break;
    }
#endif
}

void ui_reset_color(void) {
    ui_set_color(UI_COLOR_DEFAULT);
}

/* 播放提示音：成功時播雙音上升音效，警告時播低音 */
void ui_play_beep(int is_success) {
#ifdef _WIN32
    if (is_success) {
        Beep(880, 120);
        Beep(1175, 180);
    } else {
        Beep(400, 200);
    }
#else
    (void)is_success;
    printf("\a");
    fflush(stdout);
#endif
}

/* 簡易載入動畫 */
void ui_loading_animation(const char *message) {
    ui_set_color(UI_COLOR_CYAN);
    printf("\n%s [", message);
    fflush(stdout);

    for (int i = 0; i < 12; i++) {
        printf("#");
        fflush(stdout);
#ifdef _WIN32
        Sleep(45);
#else
        usleep(45000);
#endif
    }

    printf("] Done!\n");
    ui_reset_color();
}

void ui_print_divider(void) {
    printf("----------------------------------------------------------------\n");
}

void ui_print_banner(const char *title) {
    ui_set_color(UI_COLOR_CYAN);
    printf("\n================================================================\n");
    printf("  %s\n", title);
    printf("================================================================\n");
    ui_reset_color();
}

/* 繪製 ASCII 每日熱量長條圖 */
void ui_print_calorie_bar_chart(const DailySummary summaries[], int day_count, double goal_kcal) {
    if (day_count <= 0) {
        printf("No meal records available to plot.\n");
        return;
    }

    double max_cal = goal_kcal;
    for (int i = 0; i < day_count; i++) {
        if (summaries[i].total_calories > max_cal) {
            max_cal = summaries[i].total_calories;
        }
    }
    if (max_cal <= 0.0) {
        max_cal = 2000.0;
    }

    const int max_bar_width = 30;
    printf("\nDaily Calorie Intake Chart (Goal: %.0f kcal)\n", goal_kcal);
    ui_print_divider();

    for (int i = 0; i < day_count; i++) {
        double cal = summaries[i].total_calories;
        int bar_len = (int)((cal / max_cal) * max_bar_width + 0.5);
        if (bar_len < 1 && cal > 0.0) {
            bar_len = 1;
        }
        if (bar_len > max_bar_width) {
            bar_len = max_bar_width;
        }

        /* 根據是否達成每日目標進行彩色分級 */
        UiColor bar_color;
        const char *tag;
        if (cal <= goal_kcal) {
            bar_color = UI_COLOR_GREEN;
            tag = "OK";
        } else if (cal <= goal_kcal * 1.15) {
            bar_color = UI_COLOR_YELLOW;
            tag = "WARN";
        } else {
            bar_color = UI_COLOR_RED;
            tag = "OVER";
        }

        printf("%s | ", summaries[i].date);
        ui_set_color(bar_color);
        for (int b = 0; b < bar_len; b++) {
            printf("#");
        }
        for (int b = bar_len; b < max_bar_width; b++) {
            printf(" ");
        }
        printf(" %6.0f kcal [%s]\n", cal, tag);
        ui_reset_color();
    }
    ui_print_divider();
}

/* 讀取整行字串並去掉結尾換行字元 */
static int read_line_trimmed(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[len - 1] = '\0';
        len--;
    }
    return 1;
}

/* 讀取指定範圍內的整數 (防呆：輸入英文或超出範圍會要求重輸) */
int ui_read_int_range(const char *prompt, int min_val, int max_val) {
    char line[128];
    int value = 0;
    char extra = '\0';

    while (1) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, sizeof(line))) {
            return min_val;
        }
        if (sscanf(line, " %d %c", &value, &extra) == 1 &&
            value >= min_val && value <= max_val) {
            return value;
        }
        ui_set_color(UI_COLOR_RED);
        printf("[Invalid Input] Please enter an integer between %d and %d.\n", min_val, max_val);
        ui_reset_color();
    }
}

/* 讀取指定範圍內的浮點數 */
double ui_read_double_range(const char *prompt, double min_val, double max_val) {
    char line[128];
    double value = 0.0;
    char extra = '\0';

    while (1) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, sizeof(line))) {
            return min_val;
        }
        if (sscanf(line, " %lf %c", &value, &extra) == 1 &&
            value >= min_val && value <= max_val) {
            return value;
        }
        ui_set_color(UI_COLOR_RED);
        printf("[Invalid Input] Please enter a number between %.1f and %.1f.\n", min_val, max_val);
        ui_reset_color();
    }
}

/* 讀取非空白文字，並禁止逗號以免破壞 CSV 格式 */
void ui_read_text(const char *prompt, char *buffer, int max_len) {
    char line[256];

    while (1) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, sizeof(line))) {
            strncpy(buffer, "Unknown", (size_t)(max_len - 1));
            buffer[max_len - 1] = '\0';
            return;
        }
        if (strlen(line) == 0) {
            ui_set_color(UI_COLOR_RED);
            printf("[Invalid Input] Input cannot be empty.\n");
            ui_reset_color();
            continue;
        }
        if (strchr(line, ',') != NULL) {
            ui_set_color(UI_COLOR_RED);
            printf("[Invalid Input] Commas (,) are not allowed.\n");
            ui_reset_color();
            continue;
        }
        strncpy(buffer, line, (size_t)(max_len - 1));
        buffer[max_len - 1] = '\0';
        return;
    }
}

/* 讀取並驗證 YYYY-MM-DD 日期格式 */
void ui_read_date(const char *prompt, char *date_buf, int buf_size) {
    char line[128];
    int y = 0, m = 0, d = 0;
    char extra = '\0';

    while (1) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, sizeof(line))) {
            strncpy(date_buf, "2026-12-24", (size_t)(buf_size - 1));
            date_buf[buf_size - 1] = '\0';
            return;
        }
        if (strlen(line) == 10 && line[4] == '-' && line[7] == '-' &&
            sscanf(line, "%4d-%2d-%2d%c", &y, &m, &d, &extra) == 3 &&
            y >= 2000 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= 31) {
            strncpy(date_buf, line, (size_t)(buf_size - 1));
            date_buf[buf_size - 1] = '\0';
            return;
        }
        ui_set_color(UI_COLOR_RED);
        printf("[Invalid Date] Please use YYYY-MM-DD format (e.g., 2026-12-24).\n");
        ui_reset_color();
    }
}

/* 讀取性別 ('M' 或 'F') */
char ui_read_gender(const char *prompt) {
    char line[64];
    while (1) {
        printf("%s", prompt);
        if (!read_line_trimmed(line, sizeof(line))) {
            return 'M';
        }
        if (strlen(line) == 1) {
            char ch = (char)toupper((unsigned char)line[0]);
            if (ch == 'M' || ch == 'F') {
                return ch;
            }
        }
        ui_set_color(UI_COLOR_RED);
        printf("[Invalid Input] Please enter M or F.\n");
        ui_reset_color();
    }
}

/* 暫停等待使用者按 Enter 繼續 */
void ui_pause(void) {
    char dummy[32];
    printf("\nPress Enter to return to menu...");
    (void)read_line_trimmed(dummy, sizeof(dummy));
}
