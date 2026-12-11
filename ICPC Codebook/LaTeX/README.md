# 2026 Code Book（LaTeX 原始檔）

## 產生 PDF

```sh
python build.py         # 量測高度 → 最佳化排序 → XeLaTeX → ../2026 Code Book v<N>.pdf
                        # N = VERSION + 1，並寫回 VERSION；舊版本的 PDF 都會保留
python build.py 12      # 指定版本號
python build.py --dry   # 只產生 build/main.pdf，不覆蓋正式版本
```

需要 Python 3、MiKTeX（XeLaTeX）、Consolas / Cambria Math / Segoe UI Symbol 字型。
排版約 3 分鐘：目錄和內文一樣排在兩欄裡；程式碼放不下時接到下一欄（每段至少 8 行，標題不會和程式碼分開，公式區塊不切），固定剛好 25 頁，剩下的空間補網格。

## 測試

```sh
python test/run.py      # 編譯並與暴力解對拍所有模板（C:/TDM-GCC-64 g++）
python test/width.py    # 列出超過一行寬度（66 字）的程式碼行
```

## 新增演算法

1. 程式放進 `src/<章節>/xxx.cpp`，開頭寫 `// Time Complexity`、`// Usage:` 與補充說明。
2. 在 `book.py` 加一行 `(key, 標題, 'dir/file')`；key 不可重複（重複時 build 會直接報錯）。
3. 註解中用 `@{key}` 引用其他章節，產生 PDF 時會換成實際編號。
4. 寫 `test/t_xxx.cpp` 對拍，通過後再執行 `build.py`（版本號自動 +1）。

## 檔案

| 檔案 | 內容 |
| --- | --- |
| `codebook.sty` | 版面：7pt Consolas、顏色、標題、目錄、網格 |
| `book.py` | 章節結構、目錄用的短標題 `TOC_SHORT` |
| `build.py` | 語法上色、量測、排序最佳化、跨欄切分、輸出 |
| `src/` | 所有程式碼與公式（`.cpp .mk .sh .tex`） |
| `test/` | 對拍測試 |
