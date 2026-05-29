# Agent 项目规则

## 1. 项目基本信息

- 项目主题：基于 MATLAB App Designer 的典型电荷分布电场可视化系统设计。
- 课程题目：MATLAB 在电磁场课程中的应用。
- 题目要求：绘制二维或三维电场图，界面输入不同参数运行不同结果和曲线。
- 主要交付：M 文件、App Designer 文件、报告文档、报告图片、参考文章。

## 2. 技术栈与框架

- 编程环境：MATLAB Online 网页版。
- 图形界面：MATLAB App Designer。
- 核心代码：MATLAB `.m` 文件。
- App 文件：`.mlapp`。
- 报告文件：Word 或 PDF。
- 图片输出：优先使用 `.jpg`，也可使用 `.png`。
- 文件存储：MATLAB Drive。

## 3. 推荐目录约定

```text
app/       存放 App Designer 文件
src/       存放 MATLAB 函数和脚本
assets/    存放 logo、图片和报告图
docs/      存放项目文档和参考文章
report/    存放 Word/PDF 报告
```

项目文件夹应创建在 MATLAB Drive 中。代码中只使用相对路径，不使用本机绝对路径。

## 4. 代码风格约定

- 函数命名使用清晰英文动词或名词短语，例如 `calcPointChargeField`、`plotField2D`。
- 一个 `.m` 文件只负责一个明确功能。
- 计算函数不直接依赖 App Designer 控件，输入输出使用普通 MATLAB 变量。
- 绘图函数应允许传入坐标轴句柄，方便同时支持普通 figure 和 App `UIAxes`。
- 关键公式附近可以写简短中文注释，说明物理意义。
- 避免把大量计算逻辑直接写在按钮回调中。

## 5. 已知陷阱

- 点电荷位置处 `r = 0` 会导致除以 0，必须设置最小距离阈值。
- 电荷附近电场强度过大，三维曲面图可能被极值拉伸，需要限制显示范围或做归一化。
- 网格数量过大时 App 可能卡顿，应限制最大网格数量。
- 用户输入为空、非数字或范围错误时，不能继续计算。
- App Designer 中普通 `axes` 与 `uiaxes` 的绘图行为略有差异，绘图函数要兼容 `UIAxes`。
- 报告图片必须有图名和编号，文件名应与报告图号对应。
- MATLAB Online 中路径应使用 `/` 或 MATLAB 能识别的相对路径，避免 `D:\...`、`C:\...`。
- App Designer 网页版加载可能较慢，优先保证 `src/` 中的 M 文件算法可独立运行。
- 生成图片后需要确认文件已经保存到 MATLAB Drive，而不是只显示在 Figure 窗口中。

## 6. 关键指令

在 MATLAB Online 中常用：

```matlab
pwd
addpath("src")
main
```

生成图形常用：

```matlab
quiver(X, Y, Ex, Ey)
contour(X, Y, V)
surf(X, Y, E)
colorbar
```

App Designer 中错误提示常用：

```matlab
uialert(app.UIFigure, "请输入合法参数", "输入错误")
```

保存图片常用：

```matlab
if ~exist("assets/report_figures", "dir")
    mkdir("assets/report_figures")
end
exportgraphics(gcf, "assets/report_figures/fig2_1_single_charge_quiver.jpg")
```

网页版提交前常用检查：

```matlab
pwd
dir
dir("src")
dir("assets/report_figures")
```

## 7. 必须保留的课程要求

- 第一个界面必须显示设计人的学号姓名。
- 项目必须包含多个界面。
- 用户应能输入不同参数并得到不同图形或曲线。
- 需要使用多种控件。
- 非法输入要有对话框提示和出错处理。
- 报告应包含封面、目录、正文、总结、参考文献。
- 每个图形需要图名和序号。
- 电子文件夹名称应为“学号+姓名”。
- 最终文件应从 MATLAB Online / MATLAB Drive 下载后提交。

## 8. 第二章图片规则

第二章建议固定使用以下图片主题：

- 单点电荷二维电场矢量图。
- 两点电荷二维电场矢量图。
- 电偶极子电场线图。
- 电势等值线图。
- 电场强度三维曲面图。
- 参数变化对电场分布影响对比图。

图片建议统一保存到：

```text
assets/report_figures/
```

文件名建议使用：

```text
fig2_1_single_charge_quiver.jpg
fig2_2_two_charge_quiver.jpg
fig2_3_dipole_field.jpg
fig2_4_potential_contour.jpg
fig2_5_field_surface.jpg
fig2_6_parameter_compare.jpg
```

## 9. 不应写入本文件的内容

- 一次性临时需求。
- 每次运行产生的临时结果。
- 已经完成且不会复用的任务记录。
- 经常变化的个人信息、提交时间或课程通知。
- 大段第三方文档原文。
- 与本 MATLAB 电磁场项目无关的通用资料。
- 本机临时下载路径或浏览器缓存路径。
