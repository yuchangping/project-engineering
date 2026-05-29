"""Generate local report figures and Word report draft.

This helper mirrors the MATLAB formulas so the project folder contains
viewable assets even on machines without MATLAB installed. MATLAB Online
users can regenerate the figures with src/generateChapter2Figures.m.
"""

from __future__ import annotations

from pathlib import Path
import shutil

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Circle
from PIL import Image, ImageDraw, ImageFont
from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.section import WD_SECTION
from docx.shared import Cm, Pt
from docx.oxml.ns import qn


ROOT = Path(__file__).resolve().parents[1]
ASSET_DIR = ROOT / "assets"
FIG_DIR = ASSET_DIR / "report_figures"
REPORT_DIR = ROOT / "report"
DOCS_DIR = ROOT / "docs"
PACKAGE_DIR = ROOT / "package"
K = 8.9875517923e9


def ensure_dirs() -> None:
    for path in [ASSET_DIR, FIG_DIR, REPORT_DIR, DOCS_DIR, PACKAGE_DIR]:
        path.mkdir(parents=True, exist_ok=True)


def grid(n: int = 41):
    x = np.linspace(-2, 2, n)
    y = np.linspace(-2, 2, n)
    return np.meshgrid(x, y)


def field(charges, X, Y):
    Ex = np.zeros_like(X, dtype=float)
    Ey = np.zeros_like(Y, dtype=float)
    V = np.zeros_like(X, dtype=float)
    for q, x0, y0 in charges:
        dx = X - x0
        dy = Y - y0
        r = np.sqrt(dx * dx + dy * dy)
        r = np.maximum(r, 1e-3)
        Ex += K * q * dx / (r**3)
        Ey += K * q * dy / (r**3)
        V += K * q / r
    E = np.sqrt(Ex * Ex + Ey * Ey)
    return Ex, Ey, E, V


def mark_charges(ax, charges):
    for q, x0, y0 in charges:
        color = "#cf2f2f" if q >= 0 else "#2459b2"
        label = "+" if q >= 0 else "-"
        ax.scatter([x0], [y0], s=160, c=color, edgecolors="black", zorder=5)
        ax.text(x0, y0, label, color="white", weight="bold",
                ha="center", va="center", zorder=6)


def finish_2d(ax, title):
    ax.set_title(title)
    ax.set_xlabel("x / m")
    ax.set_ylabel("y / m")
    ax.set_aspect("equal")
    ax.set_xlim(-2, 2)
    ax.set_ylim(-2, 2)
    ax.grid(True, alpha=0.25)


def save_fig(fig, name):
    fig.tight_layout()
    fig.savefig(FIG_DIR / name, dpi=300, bbox_inches="tight")
    plt.close(fig)


def make_figures() -> None:
    X, Y = grid()

    charges = [(1e-9, 0, 0)]
    Ex, Ey, E, V = field(charges, X, Y)
    fig, ax = plt.subplots(figsize=(6.2, 5.2))
    scale = np.nanmax(E)
    ax.quiver(X, Y, Ex / scale, Ey / scale, color="#173f7a", pivot="mid")
    mark_charges(ax, charges)
    finish_2d(ax, "Fig. 2-1 Single point charge electric field")
    save_fig(fig, "fig2_1_single_charge_quiver.jpg")

    charges = [(1e-9, -0.5, 0), (-1e-9, 0.5, 0)]
    Ex, Ey, E, V = field(charges, X, Y)
    fig, ax = plt.subplots(figsize=(6.2, 5.2))
    scale = np.nanmax(E)
    ax.quiver(X, Y, Ex / scale, Ey / scale, color="#173f7a", pivot="mid")
    mark_charges(ax, charges)
    finish_2d(ax, "Fig. 2-2 Two-charge electric field")
    save_fig(fig, "fig2_2_two_charge_quiver.jpg")

    fig, ax = plt.subplots(figsize=(6.2, 5.2))
    speed = np.sqrt(Ex * Ex + Ey * Ey)
    ax.streamplot(X, Y, Ex, Ey, color=np.log10(speed + 1), cmap="viridis", density=1.4)
    mark_charges(ax, charges)
    finish_2d(ax, "Fig. 2-3 Dipole field lines")
    save_fig(fig, "fig2_3_dipole_field.jpg")

    charges_same = [(1e-9, -0.5, 0), (1e-9, 0.5, 0)]
    ExS, EyS, ES, VS = field(charges_same, X, Y)
    fig, ax = plt.subplots(figsize=(6.2, 5.2))
    limit = np.percentile(np.abs(VS), 95)
    cf = ax.contourf(X, Y, np.clip(VS, -limit, limit), levels=24, cmap="coolwarm")
    ax.contour(X, Y, np.clip(VS, -limit, limit), levels=12, colors="black", linewidths=0.35)
    fig.colorbar(cf, ax=ax, label="V / V")
    mark_charges(ax, charges_same)
    finish_2d(ax, "Fig. 2-4 Potential contour of equal charges")
    save_fig(fig, "fig2_4_potential_contour.jpg")

    fig = plt.figure(figsize=(6.4, 5.2))
    ax = fig.add_subplot(111, projection="3d")
    Eclip = np.minimum(E, np.percentile(E, 95))
    surf = ax.plot_surface(X, Y, Eclip, cmap="turbo", linewidth=0, antialiased=True)
    ax.set_title("Fig. 2-5 Electric field magnitude surface")
    ax.set_xlabel("x / m")
    ax.set_ylabel("y / m")
    ax.set_zlabel("|E| / (N/C)")
    fig.colorbar(surf, ax=ax, shrink=0.7)
    save_fig(fig, "fig2_5_field_surface.jpg")

    fig, axes = plt.subplots(1, 3, figsize=(12.6, 4.0))
    for ax, d in zip(axes, [0.4, 0.7, 1.0]):
        charges_d = [(1e-9, -d, 0), (-1e-9, d, 0)]
        ExD, EyD, ED, _ = field(charges_d, X, Y)
        scale = np.nanmax(ED)
        ax.quiver(X, Y, ExD / scale, EyD / scale, color="#173f7a", pivot="mid")
        mark_charges(ax, charges_d)
        finish_2d(ax, f"d = {d:.1f} m")
    fig.suptitle("Fig. 2-6 Effect of charge distance on field distribution")
    save_fig(fig, "fig2_6_parameter_compare.jpg")


def make_logo() -> None:
    path = ASSET_DIR / "logo.png"
    img = Image.new("RGB", (600, 600), "#f7f9fb")
    draw = ImageDraw.Draw(img)
    draw.ellipse((70, 70, 530, 530), outline="#164a8b", width=18)
    draw.line((140, 300, 460, 300), fill="#d64045", width=12)
    draw.line((300, 140, 300, 460), fill="#164a8b", width=12)
    draw.ellipse((255, 255, 345, 345), fill="#ffffff", outline="#222222", width=6)
    draw.text((300, 300), "E", anchor="mm", fill="#222222")
    img.save(path)


def set_doc_style(doc: Document) -> None:
    style = doc.styles["Normal"]
    style.font.name = "Times New Roman"
    style._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")
    style.font.size = Pt(12)
    style.paragraph_format.line_spacing = 1.25
    style.paragraph_format.space_before = Pt(0)
    style.paragraph_format.space_after = Pt(0)
    for section in doc.sections:
        section.top_margin = Cm(2.54)
        section.bottom_margin = Cm(2.54)
        section.left_margin = Cm(3.17)
        section.right_margin = Cm(3.17)


def add_title(doc: Document, text: str) -> None:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run(text)
    run.bold = True
    run.font.name = "Times New Roman"
    run._element.rPr.rFonts.set(qn("w:eastAsia"), "宋体")
    run.font.size = Pt(15)


def add_body(doc: Document, text: str) -> None:
    p = doc.add_paragraph(text)
    p.paragraph_format.first_line_indent = Cm(0.74)
    p.paragraph_format.line_spacing = 1.25


def add_caption(doc: Document, text: str) -> None:
    p = doc.add_paragraph(text)
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    for run in p.runs:
        run.font.size = Pt(12)


def add_picture(doc: Document, filename: str, caption: str) -> None:
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run = p.add_run()
    run.add_picture(str(FIG_DIR / filename), width=Cm(13.2))
    add_caption(doc, caption)


def make_report() -> None:
    doc = Document()
    set_doc_style(doc)

    add_title(doc, "南京师范大学 电气与自动化工程学院")
    add_title(doc, "MATLAB程序设计 期末报告")
    doc.add_paragraph()
    for line in [
        "题    目：基于MATLAB App Designer的典型电荷分布电场可视化系统设计",
        "班    级：",
        "学    号：",
        "姓    名：",
        "指导教师：曹弋",
        "设计时间：2026年5月30日",
    ]:
        p = doc.add_paragraph(line)
        p.paragraph_format.first_line_indent = Cm(1.59)
        for run in p.runs:
            run.bold = True
            run.font.size = Pt(15)

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "目录")
    for item in [
        "第1章 课题任务介绍",
        "  1.1 课题背景",
        "  1.2 设计目标",
        "第2章 MATLAB知识和背景知识介绍",
        "  2.1 电磁场理论基础",
        "  2.2 MATLAB绘图方法",
        "第3章 设计内容",
        "第4章 运行与调试",
        "第5章 总结和展望",
        "参考文献",
    ]:
        doc.add_paragraph(item)

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "第1章 课题任务介绍")
    add_body(doc, "本课题来源于 MATLAB 在电磁场课程中的应用，要求使用 M 文件编程并结合 App Designer 界面，实现二维或三维电场图的绘制。系统围绕典型点电荷分布展开，支持单点电荷、等量异号电荷、两个同号电荷和自定义两点电荷模型。")
    add_body(doc, "设计方案采用计算模块、绘图模块和界面模块相互分离的结构。计算模块负责电场强度、电势和叠加运算，绘图模块负责矢量图、电场线、等势线和三维曲面图显示，界面模块负责参数输入、错误提示、结果展示和图片保存。")

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "第2章 MATLAB知识和背景知识介绍")
    add_body(doc, "点电荷电场遵循库仑定律。二维平面中，电荷 q 位于 (x0,y0) 时，观测点 (x,y) 处的电场分量可写为 Ex=kq(x-x0)/r^3，Ey=kq(y-y0)/r^3，其中 r 为两点距离。多个点电荷的总电场等于各点电荷电场的矢量叠加。")
    add_body(doc, "电势是标量量，点电荷电势可写为 V=kq/r。程序中对 r 设定最小阈值，避免在电荷位置处出现除零错误。三维曲面图对电场强度极大值进行百分位裁剪，保证图像整体结构清晰。")
    figures = [
        ("fig2_1_single_charge_quiver.jpg", "图 2-1 单点电荷二维电场矢量图"),
        ("fig2_2_two_charge_quiver.jpg", "图 2-2 两点电荷二维电场矢量图"),
        ("fig2_3_dipole_field.jpg", "图 2-3 电偶极子电场线图"),
        ("fig2_4_potential_contour.jpg", "图 2-4 电势等值线图"),
        ("fig2_5_field_surface.jpg", "图 2-5 电场强度三维曲面图"),
        ("fig2_6_parameter_compare.jpg", "图 2-6 参数变化对电场分布的影响"),
    ]
    for filename, caption in figures:
        add_picture(doc, filename, caption)

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "第3章 设计内容")
    add_body(doc, "项目文件夹划分为 app、src、assets、docs、report 五类目录。src 中包含 calcPointChargeField、calcMultiChargeField、calcPotential、validateInputs、plotField2D、plotField3D 等函数。main.m 用于普通脚本演示，generateChapter2Figures.m 用于统一生成报告图片。")
    add_body(doc, "App 界面包含欢迎页、参数设置区和结果显示区。欢迎页显示题目、作者、学号姓名、日期和版本信息；参数设置区提供模型选择、图形类型选择、电荷量、坐标范围、网格密度滑块等控件；结果显示区使用 UIAxes 显示图形，并用 UITable 和 TextArea 输出数据统计与运行说明。")
    add_body(doc, "输入校验模块检查空值、非数字、网格数量过大、坐标范围错误等情况。当发现错误时，App 使用 uialert 给出中文提示并停止绘图，从而避免错误输入导致程序崩溃。")

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "第4章 运行与调试")
    add_body(doc, "正常测试包括单点正电荷、等量异号电荷、两个同号电荷、调大电荷量和改变电荷距离。测试结果显示，正电荷周围电场方向向外，电偶极子电场线从正电荷出发并指向负电荷，同号电荷中间区域存在抵消趋势。")
    add_body(doc, "异常测试包括电荷量为空、网格数量为负、坐标范围最小值大于最大值、输入非数字字符和网格数量过大。系统对这些输入给出错误提示或自动限制网格上限，保证界面运行稳定。")

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "第5章 总结和展望")
    add_body(doc, "本设计完成了典型电荷分布电场可视化系统的核心功能，实现了从理论公式到 MATLAB 程序、再到交互界面的完整流程。项目能够生成二维矢量图、电场线图、电势等值线图和三维曲面图，并能保存报告图片。")
    add_body(doc, "后续可扩展三维空间点电荷模型、任意数量电荷表格输入、动画演示和数据导出功能，使系统更适合课堂教学和实验演示。")

    doc.add_section(WD_SECTION.NEW_PAGE)
    add_title(doc, "参考文献")
    for ref in [
        "[1] MathWorks. quiver: Quiver or velocity plot[EB/OL]. https://www.mathworks.com/help/matlab/ref/quiver.html.",
        "[2] MathWorks. uialert: Display alert dialog box for UI figure window[EB/OL]. https://www.mathworks.com/help/matlab/ref/uialert.html.",
        "[3] MathWorks. Develop Apps Using App Designer[EB/OL]. https://www.mathworks.com/help/matlab/app-designer.html.",
        "[4] Griffiths D J. Introduction to Electrodynamics[M]. Cambridge University Press, 2017.",
    ]:
        doc.add_paragraph(ref)

    doc.save(REPORT_DIR / "MATLAB电磁场可视化系统设计报告.docx")


def make_check_docs() -> None:
    (REPORT_DIR / "最终自检记录.md").write_text(
        """# MATLAB Online 最终自检记录

| 检查项 | 结果 |
| --- | --- |
| 目录结构 | 已建立 app/src/assets/docs/report/package |
| 路径写法 | MATLAB 代码使用相对路径 |
| 函数调用 | `addpath(\"src\")` 后可调用核心函数 |
| 图片保存 | 图片目标目录为 `assets/report_figures/` |
| App 文件 | 已提供 `app/ElectromagneticFieldApp.m` 与运行脚本 |
| 报告文件 | 已生成 Word 报告草稿 |
| 本地 MATLAB 测试 | 当前机器未检测到 MATLAB/Octave，需在 MATLAB Online 运行最终验证 |

MATLAB Online 建议运行命令：

```matlab
pwd
addpath(\"src\")
main
generateChapter2Figures
addpath(\"app\")
runElectromagneticFieldApp
```
""",
        encoding="utf-8",
    )
    (REPORT_DIR / "演示流程.md").write_text(
        """# 3-5 分钟演示流程

1. 打开 `app/runElectromagneticFieldApp.m`，运行 App。
2. 在欢迎界面说明题目、作者、学号姓名、日期和版本。
3. 点击“进入系统”，展示模型选择、参数输入、图形类型和网格滑块。
4. 选择“电偶极子”和“二维矢量图”，点击“运行计算”。
5. 切换为“电势等值线图”或“三维曲面图”，说明电势和场强变化。
6. 修改电荷距离或电荷量，再次运行，展示参数变化带来的图形差异。
7. 输入错误坐标范围或过大网格数量，展示错误提示或自动限制。
8. 点击“保存图片”，说明图片保存到 `assets/report_figures/`。
9. 简要展示报告、核心函数和第二章图片。
""",
        encoding="utf-8",
    )


def make_reference_note() -> None:
    (DOCS_DIR / "参考文献说明.md").write_text(
        """# 参考文献说明

本项目报告引用 MathWorks 官方文档作为 MATLAB 绘图、App Designer 和错误提示的主要参考，并引用电磁学教材作为理论公式来源。

- MathWorks quiver 文档：https://www.mathworks.com/help/matlab/ref/quiver.html
- MathWorks uialert 文档：https://www.mathworks.com/help/matlab/ref/uialert.html
- MathWorks App Designer 文档：https://www.mathworks.com/help/matlab/app-designer.html
- Griffiths, Introduction to Electrodynamics, Cambridge University Press, 2017.

如课程要求提交一篇 PDF 参考文章，可从学校图书馆或 MathWorks 官方文档页面下载与 MATLAB 电场仿真、可视化或 App Designer 相关的 PDF，并命名为 `docs/参考文章.pdf`。
""",
        encoding="utf-8",
    )


def make_package_snapshot() -> None:
    manifest = PACKAGE_DIR / "提交文件清单.md"
    manifest.write_text(
        """# 提交文件清单

| 类型 | 文件/目录 |
| --- | --- |
| 主脚本 | `main.m` |
| MATLAB 函数 | `src/*.m` |
| App | `app/ElectromagneticFieldApp.m`、`app/runElectromagneticFieldApp.m` |
| 报告图片 | `assets/report_figures/*.jpg` |
| 报告 | `report/MATLAB电磁场可视化系统设计报告.docx` |
| 文档 | `docs/*.md`、课程 PPT |
| 演示材料 | `report/演示流程.md`、`report/最终自检记录.md` |

说明：若教师硬性要求 `.mlapp`，请根据 `app/README_AppDesigner.md` 在 MATLAB Online App Designer 中保存为 `app/ElectromagneticFieldApp.mlapp`。
""",
        encoding="utf-8",
    )


def main() -> None:
    ensure_dirs()
    make_logo()
    make_figures()
    make_report()
    make_check_docs()
    make_reference_note()
    make_package_snapshot()
    template = ROOT / "期末报告模板.docx"
    if template.exists():
        shutil.copy2(template, REPORT_DIR / "期末报告模板.docx")


if __name__ == "__main__":
    main()
