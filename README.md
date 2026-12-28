# 終極密碼大挑戰

高階程式語言實習 期末專題

## 編譯

```
gcc main.c game.c rank.c ui.c -o game.exe
```

## 檔案

- main.c：主選單
- game.c / game.h：猜數字、算分數、電腦示範（遞迴）
- rank.c / rank.h：排行榜存檔讀檔、排序、統計
- ui.c / ui.h：顏色、音效、視窗（Win32 API）
