# 智能小车设计报告（LaTeX + GitHub Actions）

一份中文项目报告模板：本地只写 `.tex` 和源码，**不用装 LaTeX**；`git push` 后由 GitHub Actions
自动用 XeLaTeX 编译成 PDF，可直接下载或随 Release 发布。

报告里的代码清单通过 `minted` 直接引用 `src/` 下的源文件，源码改了 PDF 就跟着改，
不会出现"文档里的代码和实际代码对不上"。

## 工作流

```
本地编辑 .tex / src/*.c
        │
        ▼  git commit && git push
GitHub Actions（ubuntu-latest）
        │  xu-cheng/latex-action@v4
        │  Debian + 完整 TeX Live + python3-pygments
        │  latexmk -xelatex -shell-escape main.tex
        ▼
    main.pdf
        ├── 每次 push：Actions → Artifacts → report-pdf
        └── git tag v1.0：自动附到 GitHub Release
```

## 目录结构

```
.
├── main.tex                     # 主文件：导言区、封面、摘要、目录、参考文献、附录
├── sections/
│   ├── 01-overview.tex          # 项目概述 + TikZ 系统框图
│   ├── 02-hardware.tex          # 硬件设计
│   ├── 03-software.tex          # 软件设计、PID 公式、代码引用
│   └── 04-results.tex           # 实验数据、分析、总结与展望
├── src/                         # 你的真实源码放这里
│   ├── main.c
│   ├── pid.c
│   └── pid.h
├── figures/                     # 图片放这里
├── .github/workflows/build.yml  # 自动编译流水线
└── .gitignore                   # 忽略 LaTeX 中间产物与 PDF
```

`src/` 里目前是**示例骨架**（五路红外循迹 + PID 差速控制），把它换成你自己的工程代码即可；
`sections/` 里带 `% TODO` 的文字同样需要替换。

## 怎么用

**一句话：写内容只碰 `sections/` 和 `src/`；`main.tex` 只改封面和摘要；其余配置文件不用动。**

### 第一次打开，按这个顺序改

1. `main.tex` 第 54–56 行 —— 标题、作者、指导教师、日期；第 61–68 行 —— 摘要与关键词。
2. `sections/01` ~ `04-*.tex` —— 把带 `% TODO` 的示例文字换成你的内容，这是主要工作量。
3. `src/` —— 换成你自己的工程源码，报告里的代码清单会自动跟着变。
4. `figures/` —— 放实物照片、波形图、框图截图。

`build.yml`、`.gitignore`、`figures/.gitkeep` 以及 `main.tex` 的导言区（宏包、字体、代码样式）都已配好，不用改。

### 写内容时够用的语法

| 想做什么 | 怎么写 |
| --- | --- |
| 新起一节 | `\section{小节标题}`；再下一级用 `\subsection{...}` |
| 加粗 / 强调 | `\textbf{加粗}` / `\emph{强调}` |
| 编号列表 | `\begin{enumerate}\item 第一项 \item 第二项\end{enumerate}` |
| 公式 | 行内 `$E=mc^2$`；独立成行用 `\begin{equation}...\end{equation}` |
| 表格 | 直接照抄 `02-hardware.tex` 里的表格，只改单元格文字 |
| 引用图 / 表 | `如图~\ref{fig:block} 所示`，标签来自 `\label{fig:block}` |
| 引用文献 | `见文献~\cite{pid}`，条目在 `main.tex` 末尾的 `thebibliography` 里 |
| 插入代码 | `\inputminted{c}{src/你的文件.c}` |
| 插入图片 | 先放 `figures/`，再 `\includegraphics[width=0.7\textwidth]{figures/xx.png}` |
| 中文 | 直接打字，不需要包任何命令 |

两个最容易踩的坑：正文里写百分号要写成 `\%`（`%` 是注释符）；`&`、`#`、`_`、`$` 分别要写成 `\&`、`\#`、`\_`、`\$`。

### 每次改完，固定三条命令

```bash
git add .
git commit -m "补完硬件章节"
git push
```

然后去 GitHub → **Actions** → 等 1–3 分钟 → 点这次运行 → **Artifacts** → `report-pdf` 下载 PDF。

### 本机看不到 PDF 是正常的

你选的是云端编译，本机没装 TeX，编辑器里不会有"预览"按钮。想所见即所得，按下面的「可选的本地编译」装环境，或者让我帮你装 MiKTeX 并配好 VS Code 的 LaTeX Workshop。

## 首次推送到 GitHub

本机目前 git 已安装，但还没有配置提交身份，也没装 GitHub CLI。按下面走一遍即可：

```bash
# 1. 配置提交身份（只需一次，换成你自己的）
git config --global user.name "你的名字"
git config --global user.email "you@example.com"

# 2. 在 GitHub 网页新建一个**空仓库**
#    不要勾选 Add README / .gitignore / license，避免推送冲突
#    记下地址：https://github.com/<用户名>/<仓库名>.git

# 3. 关联并推送（本仓库已执行过 git init，可跳过）
git add .
git commit -m "init: 智能小车报告 LaTeX 模板"
git remote add origin https://github.com/<用户名>/<仓库名>.git
git push -u origin main
```

推送后到仓库的 **Actions** 页看编译日志，绿了就能下载 PDF。

## 如果 GitHub 仓库已经有 README

在 GitHub 新建仓库时勾了 "Add a README file"，远端就会有一个初始提交；
本地也有自己的 `README.md`（这份完整使用说明）。两边历史互不相关，且文件名相同，
直接 `git push` 会被拒绝（`non-fast-forward`），`README.md` 也会冲突。按下面做**一次**即可，
之后就回到正常的三连命令。

先看看远端那份 README 有没有你写的内容（有就先复制出来备份）：

```bash
git fetch origin
git show origin/main:README.md
```

GitHub 自动生成的通常只有一行 `# 仓库名`，没有保留价值，直接用本地这份覆盖：

```bash
# 0. 配置身份并提交本地内容（只需一次）
git config --global user.name "你的名字"
git config --global user.email "you@example.com"
git add .
git commit -m "init: 智能小车报告 LaTeX 模板"

# 1. 关联远端并拉下远端历史（两边历史无关，必须加这个参数）
git remote add origin https://github.com/<用户名>/<仓库名>.git
git pull origin main --allow-unrelated-histories

# 2. 此时会提示 README.md 冲突（双方都新增），保留本地这份完整说明
git checkout --ours README.md
git add README.md
git commit -m "merge: 采用本地完整 README"

# 3. 推送
git push -u origin main
```

两点注意：

- 远端默认分支若是 `master`，把上面命令里的 `main` 全部换成 `master`。
- merge 状态下 `--ours` 指的是**本地版本**；写成 `--theirs` 会反过来用远端那份覆盖，别搞反。

之后每次改动照常：

```bash
git add . && git commit -m "补完硬件章节" && git push
```

## 怎么拿到 PDF

| 场景 | 位置 |
| --- | --- |
| 每次 push / PR | Actions → 本次运行 → Artifacts → `report-pdf` |
| 手动触发 | Actions → 编译 LaTeX 报告 → Run workflow |
| 正式版本 | `git tag v1.0 && git push origin v1.0`，PDF 自动附到 Releases |

PDF **不提交进仓库**（已在 `.gitignore` 中排除），避免二进制文件污染版本历史。

## 写作要点

- **中文**：主文件用 `\documentclass[UTF8, fontset=fandol]{ctexrep}`。Fandol 是 TeX Live 自带字体，
  CI 容器里可用；**不要改成 `fontset=windows` / `mac`**，否则云端找不到字体直接编译失败。
- **插入代码**：行内片段用 `\begin{minted}{c} ... \end{minted}`；
  整份源码用 `\inputminted{c}{src/xxx.c}`，路径相对仓库根目录。
  支持 C/C++/Python/Arduino/Verilog 等，把 `{c}` 换成对应语言名即可。
- **插入图片**：放到 `figures/`，用 `\includegraphics[width=0.7\textwidth]{figures/xxx.png}`。
- **参考文献**：目前用 `thebibliography` 手写，不需要 bibtex，CI 一次编译就能出结果；
  文献多了再换 `biblatex + biber`。
- **新增章节**：写 `sections/05-xxx.tex`，在 `main.tex` 里加一行 `\input{sections/05-xxx}`。

## 可选的本地编译

想在本机实时预览再装环境（首次约几百 MB，MiKTeX 可按需拉包）：

```bash
pip install Pygments
latexmk -xelatex -shell-escape main.tex
```

必须带 `-shell-escape`，否则 minted 无法调用 `pygmentize`。

## 排错

| 现象 | 处理 |
| --- | --- |
| `pygmentize` not found | 检查 `build.yml` 的 `extra_system_packages: "python3-pygments"` 是否被改动 |
| `Package minted Error: You must invoke LaTeX with -shell-escape` | `latexmk_shell_escape: true` 必须保留 |
| 中文变成方块 / 字体找不到 | 确认 `fontset=fandol` 与 `latexmk_use_xelatex: true` |
| `_minted-main/` 被提交 | 已被 `.gitignore` 排除，`git rm -r --cached _minted-main` 可清理历史 |
| 编译失败想看细节 | Actions 日志里搜 `!` 开头的 TeX 报错行，或 `main.log` |
