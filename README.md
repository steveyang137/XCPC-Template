# ICPC / CCPC 算法模板

这是供竞赛现场查阅和打印的算法 Notebook。把自己维护的代码片段和算法说明放进
`code/`，构建时会按目录结构生成章节、目录和带内部链接的 PDF。片段可以只包含宏、
循环、函数或状态转移表达式，构建过程会直接排版这些内容。

## 目录结构

~~~text
XCPC-Template/
├── main.tex         LaTeX 主文档和排版逻辑
├── config.tex       学校、队伍、字体和版面设置
├── generate.py      扫描、生成索引、构建、监听和清理
├── Makefile         Linux / WSL 常用命令
├── README.md
├── .gitignore
├── code/            按主题组织的片段和说明，可继续嵌套
├── tests/           生成器测试及本地算法验证程序
└── build/           自动生成，包含 ICPC-Notebook.pdf
~~~

`code/` 预留公共模板、基础算法、搜索、数据结构、树论、图论、动态规划、数论、
线性代数、组合数学、博弈论、计算几何、字符串和杂项。主题目录可以按自己的习惯组织。

## 安装依赖

需要 Python 3.8+、XeLaTeX 和 latexmk。Python 脚本只用标准库，排版所需的宏包和默认
字体由 TeX Live 提供。

### Arch Linux

~~~bash
sudo pacman -Syu --needed python make texlive-xetex texlive-latex \
  texlive-latexrecommended texlive-latexextra texlive-langchinese \
  texlive-fontsrecommended texlive-binextra
~~~

`texlive-binextra` 提供 latexmk，`texlive-langchinese` 提供 ctex 和 Fandol 中文字体。
[Arch Linux TeX Live 包列表](https://archlinux.org/packages/extra/any/texlive-texmf/)

### Windows

安装 [Python](https://www.python.org/downloads/windows/) 和
[TeX Live](https://tug.org/texlive/acquire-netinstall.html)，安装后重新打开 PowerShell，
用 `python --version`、`xelatex --version` 和 `latexmk -v` 检查 PATH。TeX Live 的
默认完整安装包含所需宏包、字体及 latexmk。如果选了精简安装，用 TeX Live Manager
补齐 XeTeX、中文、LaTeX 推荐与扩展宏包、推荐字体和辅助工具集合。
[TeX Live Windows 安装说明](https://tug.org/texlive/windows.html)

### WSL

在 Ubuntu 或 Debian 的 WSL 终端运行。Arch WSL 使用上述 Arch 命令。

~~~bash
sudo apt update
sudo apt install python3 make latexmk texlive-xetex texlive-lang-chinese \
  texlive-latex-extra texlive-fonts-recommended
~~~

可以从 Windows 的资源管理器或 WSL 内的 PDF 阅读器打开产物。使用 WSL 的 TeX 工具时，
建议把项目放在 Linux 主目录下。
[Ubuntu TeX Live 包列表](https://packages.ubuntu.com/search?keywords=texlive)

## 添加片段和说明

取用板子、配置容量和编译验证的示例见 [Template 使用教程](Template使用教程.md)。

1. 将 UTF-8 编码的源文件放入 `code/` 对应目录。例如文件
   `code/03-数据结构/01-并查集/02-带权并查集.hpp` 会显示为「数据结构 / 并查集 /
   带权并查集」三级标题。
2. 同级目录和文件按名称一起自然排序。例如 `2-名称` 在 `10-名称` 前。
   文件与目录名称开头的「ASCII 数字 + 连字符」只用于排序，其他连字符会留在标题中。
3. 将算法说明写成 `.tex` 正文文件，可直接使用 `\[...\]`、`align`、`tabular`、
   `itemize` 等 LaTeX 环境。在任意目录下放 `00-说明.tex`，会把说明插在该目录
   标题之后、其他内容之前。顶层 `code/00-说明.tex` 会排在目录之后。
4. 新增、移动或删除源文件后直接重新构建。生成器会跳过空目录、隐藏项、符号链接、
   常见临时文件和未支持的后缀。第五级及更深的内容使用子段落标题，超深标题会带上
   第五级起的父目录名。

| 后缀 | 排版方式 |
| --- | --- |
| `.hpp`、`.h`、`.inc`、`.cpp` | C++ 语法高亮，支持不完整片段 |
| `.c`、`.py`、`.sh` | C、Python、Bash 语法高亮 |
| `.tex` | 通过 `\input` 导入正文 |
| `.txt` | 等宽纯文本，保留换行、连续空格和缩进 |

LaTeX 通过 `build/snippets/` 中的 ASCII 路径读取源文件的原字节副本。说明文件中的
`\input` 等资源路径以项目根目录为基准。需要手动引用的辅助 `.tex` 建议
放在 `code/` 外，以免它也作为正文自动收录。

## 构建和实时预览

| 操作 | Make | Python |
| --- | --- | --- |
| 构建 PDF | `make` 或 `make pdf` | `python generate.py --build` |
| 仅生成索引 | `make generate` | `python generate.py` |
| 清理产物 | `make clean` | `python generate.py --clean` |
| 实时构建 | `make watch` | `python generate.py --watch` |

在 Linux / WSL 中可将 `python` 换成 `python3`。Windows 可以直接用 PowerShell 的
Python 命令。从其他目录调用时，传入 `generate.py` 的完整路径，脚本会定位项目根目录。

构建后用支持自动刷新的 PDF 阅读器打开 `build/ICPC-Notebook.pdf`。监听模式每半秒
检查收录的源文件、`main.tex`、`config.tex` 和 Git 提交号，首次启动立即构建。
修改、添加、移动和删除都会触发重建。发生编译错误后可以直接保存修复，监听会再次构建。
用 Ctrl+C 退出。
说明文件若引用了扫描范围外的资源，单独修改这些资源后可手动运行构建。

`make main.pdf` 会额外更新项目根目录的 `main.pdf`。每页页脚显示北京时间的构建日期。
构建 ID 是排版源文件、生成脚本和收录片段文件名及内容的 SHA-256 前 12 位。有 Git 时
页脚也显示短提交号，因此可以区分同一提交上的不同本地改动。日期和两个编号都会写入
`build/version.tex`。
用编辑器直接编译 `main.tex` 时，先运行 `make generate` 或 `python generate.py`
刷新索引和编号。

推送到 `main` 后，GitHub Actions 自动构建并发布
[最新 Notebook](https://github.com/steveyang137/XCPC-Template/releases/latest)。
每个 Release 附 `main.pdf`、`main.tex` 和 `tex-source.zip`。源包包含配置、生成的索引、
编译编号和被引用的代码片段。解压后在包的根目录运行 `latexmk -xelatex main.tex` 即可重排。

## 调整排版

修改 `config.tex`。学校和队伍可通过 `\NotebookSchool`、`\NotebookTeam` 设置。
`\NotebookPaper` 接受 geometry 的纸张选项，例如 `a4paper` 或 `letterpaper`，
`\NotebookMargins` 使用 geometry 的边距写法，`\NotebookColumns` 填 1 或 2。
`\NotebookBodyFont` 和 `\NotebookCodeFont` 分别设置正文和代码字号。
用 `\NotebookLineNumbersfalse` 关闭代码行号，`\NotebookTocDepth` 用 0–5 控制
目录和 PDF 书签深度。页眉页脚、字体变体和高亮灰度也在同一文件中设置。

双栏中的公式或表格以 `\columnwidth` 为宽度。需要通栏表格时可以在双栏模式中使用
`table*`。

## 测试

~~~bash
python3 -m unittest discover -s tests -v
~~~

生成器测试会使用独立的临时目录，无须安装 TeX。Windows 使用 `python` 即可。
算法测试程序也可以放到 `tests/`。例如，测试文件可通过
`#include "../code/03-数据结构/01-并查集/01-普通并查集.hpp"` 引入你自己添加的
片段，在测试程序里提供依赖、定义和 `main`。安装 C++ 编译器后，可以从项目根目录
用 `g++ -std=c++17 tests/check.cpp -o tests/bin/check` 编译自己的测试，先创建
`tests/bin/`。测试源文件不会收录进 Notebook。

## 常见问题

- **找不到字体**。用 `kpsewhich FandolSong-Regular.otf` 和
  `kpsewhich lmmono10-regular.otf` 检查默认字体。如果找不到，补装中文和推荐字体包。
  如果日志提示 `Missing character`，当前字体可能没有该字形。可在
  `\NotebookFonts` 中换用已安装的 Noto CJK 字体，并一并更新粗体、斜体选项。
- **出现乱码或 UTF-8 错误**。在编辑器中把代码、正文和配置保存为 UTF-8。脚本会报告
  无法按 UTF-8 解码的文件路径。
- **LaTeX 报错**。查看终端第一条错误和 `build/ICPC-Notebook.log`。若错误出现在
  `build/snippets/` 下的副本中，可在 `build/contents.tex` 找到导入语句上一行
  标注的原文件路径。按日志行号修正原正文后重新构建。
- **无法更新 PDF**。若阅读器锁定文件，关闭该文件后重试。需要从头构建时运行
  `make clean` 后再运行 `make`，或使用相应的 Python 命令。

## 许可证

本项目采用 [MIT 许可证](LICENSE)。
