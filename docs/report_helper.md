# FitTrack CLI 期末專題報告小幫手 (`docs/report_helper.md`)

這份文件整理了本專題的**系統流程圖**、**模組架構圖**、**課堂核心技術對應**、**自訂 Library 設計理由**，以及 **課外延伸技術（`math.h` 與 Win32 API）** 的白話解說，可直接貼進投影片或書面報告中，也方便口頭 Demo 時快速回答老師提問。

---

## 一、主程式執行流程圖 (Mermaid)

```mermaid
flowchart TD
    Start(["開始程式 main()"]) --> Init["初始化終端機 UTF-8 與載入動畫<br/>ui_init_console() / ui_loading_animation()"]
    Init --> CheckData["檢查 data/ 資料夾與檔案<br/>ensure_default_data_files()"]
    CheckData --> LoadData["讀入個人資料、重訓與飲食紀錄<br/>load_profile() / load_workouts() / load_meals()"]
    LoadData --> Menu["顯示主選單與目前摘要<br/>do-while 主迴圈"]
    Menu --> Input["安全讀取選單編號 0-5<br/>ui_read_int_range()"]
    Input --> Switch{"switch(choice) 分流"}

    Switch -->|"1"| F1["個人資料與健康指標<br/>BMI / BMR / TDEE 計算與更新"]
    Switch -->|"2"| F2["重訓紀錄管理子選單<br/>列出 / 新增 / 刪除 / 依日期查詢 / 1RM"]
    Switch -->|"3"| F3["飲食與熱量管理子選單<br/>列出 / 新增 / 刪除 / 依日期查詢 / 達標檢查"]
    Switch -->|"4"| F4["統計分析與視覺化<br/>每日平均熱量 / 標準差 / ASCII 長條圖"]
    Switch -->|"5"| F5["匯出統計週報<br/>寫入 data/summary.txt"]
    Switch -->|"0"| SaveExit["儲存所有資料到 data/<br/>save_profile / save_workouts / save_meals"]

    F1 --> Menu
    F2 --> Menu
    F3 --> Menu
    F4 --> Menu
    F5 --> Menu
    SaveExit --> End(["結束程式 return 0"])
```

---

## 二、三人分工模組架構圖 (Mermaid)

```mermaid
flowchart TD
    Common["common.h<br/>共用 struct 定義與常數<br/>(UserProfile / WorkoutRecord / MealRecord / DailySummary)"]
    Main["main.c<br/>主程式選單與流程控制"]

    subgraph Lib1["組員：范椲誠 / feature/fitness.calc<br/>自訂 Library 1 (數學計算)"]
        FC["fitness_calc.h / fitness_calc.c<br/>BMI, BMR, TDEE, Epley 1RM, 平均與標準差"]
        MathH["標準數學函式庫 math.h<br/>pow() / sqrt() / round()"]
        FC --> MathH
    end

    subgraph Lib2["組員：符畇鋐 / feature/data-io<br/>自訂 Library 2 (資料存取)"]
        DIO["data_io.h / data_io.c<br/>CSV 讀寫、新增/刪除/查詢、匯出週報"]
        Files["data/ 相對路徑文字檔<br/>profile.txt / workouts.txt / meals.txt / summary.txt"]
        DIO --> Files
    end

    subgraph Lib3["組長：吳竑諭 / feature/ui-main<br/>自訂 Library 3 (介面互動) + 主程式"]
        UI["ui_helper.h / ui_helper.c<br/>彩色輸出、提示音、載入動畫、長條圖、防呆輸入"]
        WinAPI["Win32 API windows.h (#ifdef _WIN32)<br/>SetConsoleOutputCP / SetConsoleTextAttribute / Beep / Sleep"]
        UI --> WinAPI
    end

    Main --> Common
    Main --> FC
    Main --> DIO
    Main --> UI
    FC --> Common
    DIO --> Common
    DIO --> FC
    UI --> Common
```

---

## 三、課堂核心技術對應表（口頭報告白話解說）

| 課堂技術 | 對應檔案與函式位置 | 白話解釋（可直接照念） |
| :--- | :--- | :--- |
| **1. 陣列 (Array) 與結構 (Struct)** | `common.h` (`WorkoutRecord`, `MealRecord`)<br>`main.c` (`workouts[MAX_WORKOUTS]`, `meals[MAX_MEALS]`)<br>`data_io.c` (`delete_workout`, `search_workouts_by_date`) | 用 `struct` 把同一筆紀錄的不同欄位（日期、動作、重量、次數、組數）打包在一起，再用固定大小陣列集中管理多筆資料。刪除資料時用 `for` 迴圈把後面的元素往前搬一格，維持陣列連續性。 |
| **2. 指標 (Pointer)** | `data_io.c` (`add_workout`, `delete_workout`, `load_profile`)<br>`fitness_calc.c` (`calc_bmr`, `calc_tdee`, `calc_workout_volume`) | 當函式需要「直接修改呼叫端變數」（例如把 `workout_count` 加 1 或減 1）時，透過傳址呼叫（傳入 `int *count`）改寫原本的值；而只讀取不修改的大結構體則傳入 `const UserProfile *profile`，省記憶體又安全。 |
| **3. 檔案讀寫 (File I/O)** | `data_io.c` (`ensure_default_data_files`, `load_workouts`, `save_workouts`, `load_meals`, `save_meals`, `export_summary_report`) | 使用標準 `FILE *` 搭配 `fopen`、`fgets`、`sscanf`、`fprintf`、`fclose`，把重訓與飲食資料以逗號分隔（CSV）存成純文字檔。每次開啟程式會自動讀檔、程式若找不到檔案會自動建立預設範例檔，還能一鍵輸出整理好的 `data/summary.txt` 統計週報。 |
| **4. 迴圈與條件分流 (`do-while` + `switch`)** | `main.c` (`main`, `handle_workout_menu`, `handle_meal_menu`)<br>`ui_helper.c` (`ui_read_int_range`, `ui_read_date`) | 主程式用 `do-while` 讓系統持續回到選單，直到使用者輸入 `0` 才存檔離開；搭配 `switch-case` 清楚分流 5 大功能。輸入防呆則用 `while (1)` 搭配 `fgets` 檢查格式，輸入亂碼也不會造成無窮迴圈或當機。 |

---

## 四、為什麼要設計「自訂 Library (`.h` / `.c`)」？

1. **方便 3 人平行分工與 Git Branch 協作**：
   把專案切成 `fitness_calc`（數學計算）、`data_io`（檔案與資料管理）、`ui_helper`（終端機互動介面）三個獨立模組，三位組員可以各自開 Git branch 寫自己的 `.h/.c`，最後合併時幾乎不會發生程式碼衝突。
2. **介面與實作分離，主程式更乾淨**：
   `.h` 檔只宣告「這個模組提供哪些功能（函式原型）」，`.c` 檔才寫「具體怎麼做」。`main.c` 只需要 `#include` 標頭檔就能呼叫，不會全部塞成上千行難以閱讀的義大利麵程式碼。
3. **標頭檔防重複引入（Include Guard）**：
   每個 `.h` 都加上 `#ifndef ... #define ... #endif`，確保多個 `.c` 檔同時引用 `common.h` 時不會出現重複定義的編譯錯誤。
4. **好測試、好除錯、好擴充**：
   例如未來想把 1RM 公式換成 Brzycki 公式，只要修改 `fitness_calc.c` 的一行程式碼，完全不需要動到 `main.c` 或檔案讀寫邏輯。

---

## 五、課外延伸技術說明

### 1. `<math.h>` 數學函式庫（位於 `fitness_calc.c`）

| 使用函式 | 應用功能 | 白話解釋 |
| :--- | :--- | :--- |
| `pow(x, 2.0)` | `calc_bmi()`、`calc_std_dev()` | 計算平方值。在 BMI 中用來算「身高(公尺)的平方」；在每日熱量標準差中用來算「每天熱量與平均值的差平方」。 |
| `sqrt(x)` | `calc_std_dev()` | 計算平方根。把每日熱量的變異數開根號，得到標準差（Std Dev），用來判斷使用者每天吃進去的熱量穩不穩定。 |
| `round(x)` | `calc_bmr()`、`calc_tdee()`、`calc_epley_1rm()` | 將浮點數做四捨五入，讓基礎代謝率（BMR）、每日總消耗熱量（TDEE）與預估最大肌力（1RM）顯示更直覺整齊。 |

### 2. Win32 API `<windows.h>`（位於 `ui_helper.c`）

> 為了讓使用 macOS 或 Linux 的組員也能順利編譯，所有 `<windows.h>` 呼叫皆已用 `#ifdef _WIN32 ... #else ... #endif` 條件編譯保護，非 Windows 環境會自動改用標準 ANSI 色碼與 `usleep`。

| 使用函式 | 應用功能 | 白話解釋 |
| :--- | :--- | :--- |
| `SetConsoleOutputCP(65001)` / `SetConsoleCP(65001)` | `ui_init_console()` | 將 Windows 終端機編碼切為 UTF-8，避免在不同電腦上執行時發生字元亂碼。 |
| `GetStdHandle` + `SetConsoleTextAttribute` | `ui_set_color()` / `ui_reset_color()` | 取得終端機輸出控制代碼並改變文字顏色：綠色代表正常/達標、黃色代表注意/提醒、紅色代表超標/輸入錯誤、青色代表標題。 |
| `Beep(freq, duration)` | `ui_play_beep()` | 讓主機發出指定頻率與毫秒數的提示音：新增紀錄或達標時播放輕快雙音（880Hz → 1175Hz），熱量超標時播放低音提醒（400Hz）。 |
| `Sleep(ms)` | `ui_loading_animation()` | 讓程式暫停指定毫秒，搭配逐格印出 `#` 字元做出終端機載入進度條動畫，提升使用體驗。 |

---

## 六、編譯與執行方式

### Windows（MSVC Visual Studio 或 MinGW gcc）
直接在專案根目錄執行：
```bat
build.bat
fittrack.exe
```

### 手動編譯指令
- **MSVC (`cl`)**（在 Developer Command Prompt 中）：
  ```bat
  cl /nologo /W4 /utf-8 /D_CRT_SECURE_NO_WARNINGS main.c fitness_calc.c data_io.c ui_helper.c /Fe:fittrack.exe
  ```
- **MinGW `gcc` / macOS / Linux**：
  ```bash
  make
  ./fittrack
  ```
  或手動執行：
  ```bash
  gcc -std=c11 -Wall -Wextra -O2 main.c fitness_calc.c data_io.c ui_helper.c -o fittrack -lm
  ```
