# AGENTS.md

## 项目定位

这是一个数据可视化课程大作业项目。核心任务是使用 Python 下载公开数据集，完成数据清洗、探索分析、可视化绘图，并为实验报告和答辩 PPT 提供可复现的图表材料。

当前推荐主题：全球 CO2 排放、GDP 与人口规模关系可视化分析。

主数据集：

- 名称：CO2 emissions vs GDP
- CSV：https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv
- Metadata：https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json

## 技术栈

- 语言：Python
- 数据处理：pandas、numpy
- 绘图：matplotlib、seaborn
- 可选交互图：plotly
- Excel 支持：openpyxl
- 文档：Markdown、Word、PPT

## 目录约定

```text
.
├── AGENTS.md
├── data/
│   ├── raw/
│   └── processed/
├── docs/
├── outputs/
│   └── figures/
├── src/
└── 数据可视化大作业/
```

约定：

- `data/raw/` 只存放下载到的原始数据，不要覆盖修改。
- `data/processed/` 存放清洗后和汇总后的 CSV。
- `outputs/figures/` 存放报告和 PPT 使用的最终图片。
- `docs/` 存放阶段计划、测试计划和架构说明。
- `数据可视化大作业/` 是课程模板、往届案例和说明材料，除非用户明确要求，不要改动。

## 代码风格

- Python 文件使用 UTF-8 编码。
- 函数、变量、字段名使用小写蛇形命名。
- 脚本应能从项目根目录运行。
- 路径使用 `pathlib.Path`。
- 不在代码中写绝对路径。
- 每个脚本尽量包含清晰的 `main()` 函数。
- 控制台输出要简洁，重点说明输入、输出、行数、字段和文件位置。
- 注释只解释不明显的处理逻辑，不重复代码字面含义。

## 数据字段约定

原始字段清洗后统一改名：

| 原始字段 | 项目字段 |
| --- | --- |
| Entity | country |
| Code | iso_code |
| Year | year |
| Per capita emissions | co2_per_capita |
| GDP per capita | gdp_per_capita |
| Population | population |
| World region according to OWID | region |

国家级分析时，优先筛选 `iso_code` 非空且长度为 3 的记录，避免 `World`、`Asia`、`Europe` 等聚合实体混入国家排名。

## 关键命令

安装依赖：

```powershell
python -m pip install pandas numpy matplotlib seaborn plotly openpyxl
```

验证环境：

```powershell
python -c "import pandas, numpy, matplotlib, seaborn, plotly, openpyxl; print('env ok')"
```

推荐执行顺序：

```powershell
python .\src\download_data.py
python .\src\prepare_data.py
python .\src\explore_data.py
python .\src\plot_country_trends.py
python .\src\plot_gdp_co2_bubble.py
python .\src\plot_region_distribution.py
python .\src\plot_latest_ranking.py
python .\src\plot_country_heatmap.py
python .\src\make_dashboard.py
```

## 可视化规则

- 每张图必须有标题、坐标轴名称、单位和图例。
- 导出 PNG 时建议设置 `dpi=200` 或更高。
- 文件名使用编号前缀，如 `01_country_trends.png`。
- 中文图表优先设置字体为 `Microsoft YaHei`。
- 图中文字不能过大，避免超过报告正文视觉层级。
- 报告中图题放在图下方，表题放在表上方。
- 每张图都要能回答一个明确分析问题。
- 图应有编号和图题，图的编号和图题置于图下方。
- 表应有编号和表题，表的编号和表题置于表上方。
- 当有两个以上子图时，使用（a）、（b）等编号，并分别说明。
- 图片和图题、表格和表题应尽量保持在同一页。
- 图尽量大，宽度建议达到页面可用宽度的二分之一到三分之二以上。
- 图中文字不能比正文大。
- 图中箭头应清晰，方向和样式尽量统一。
- 流程图优先使用 PPT、Visio 或代码绘制为矢量图，避免直接使用模糊截图。
- 图和表在前文中必须按编号引用，例如“如图1所示”“如表1所示”，不要只写“如下图所示”。
- 图表排版尽量放在段落之间，不要切断一个完整自然段。
- 表格优先使用三线表，粗线条约 1.5 磅，细线条约 0.75 磅。

## 报告写作规则

- 口语化词尽量避免。
- 句子应精简，同一个主语不要反复出现。
- 同一个术语全文统一。
- 不要一逗到底，也不要一分号到底，复杂长句应拆成短句。
- 尽量少使用“本研究”“本文”“我们”等词。
- 章节小节下级使用（1），（2），（3）等，再下一级使用①，②，③等。
- 每级标题后不要添加冒号、句号等标点。
- 段首空两格。
- 每个自然段控制在 3 到 11 行之间，过短可合并，过长应拆分。
- 摘要应分 2 到 3 个部分描述，可使用“首先”“其次”“最后”等逻辑词。
- 中文段落中使用中文全角标点。
- 避免出现过短子章节，除最后一章外，章节内容应有充分展开。
- 参考文献按 GB/T 7714-2015 顺序编码制整理。
- 参考文献中的期刊卷、期、页码或论文编号应尽量齐全。
- 参考文献中年份和页码之间使用逗号，卷期与页码之间使用冒号。

## PPT 制作规则

- 背景尽量简单，避免影响内容阅读。
- 图片尽可能大，充分利用空白区域。
- 不要出现大段文字，尽量分点阐述。
- 分段分点层次要清晰，每页只表达一个核心观点。
- 整个 PPT 的图像、表格从头到尾编号。
- 图文混排时可用细线段进行分隔。
- 大图建议铺到页面宽度的二分之一到三分之二以上。

## 已知陷阱

- Our World in Data 数据可能包含聚合实体，排名前必须筛选国家代码。
- 字段名包含空格和大小写，清洗后再写绘图脚本。
- GDP、人均排放、人口字段可能有缺失值，绘图前按图表需要删除缺失。
- `Population` 为气泡大小时需要缩放，不能直接用原值传给散点大小。
- 中文路径下运行命令时，优先使用 PowerShell 和 UTF-8 环境，避免编码问题。
- `matplotlib` 中文可能乱码，绘图脚本要统一设置字体。
- 不要用均值随意填充 GDP 或排放指标，以免影响结论。
- 课程报告要求图表编号、图题、正文引用一致。

## 工作原则

- 先保证数据下载、清洗、绘图链路可跑通，再优化图表美观。
- 优先写可重复运行的脚本，不把关键处理只放在交互式 notebook 里。
- 每个阶段完成后按 `docs/分阶段执行计划与测试.md` 做验收。
- 修改代码后至少运行对应脚本验证。
- 不要把临时缓存、无关压缩包和大体积生成文件加入最终提交材料。

## 不应写入本文件的内容

- 一次性任务清单。
- 已完成进度。
- 临时下载时间、临时文件大小等经常变化的信息。
- 第三方文档全文。
- 与当前课程项目无关的个人偏好。
