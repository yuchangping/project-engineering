from __future__ import annotations

from pathlib import Path

from PIL import Image
from pptx import Presentation
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.dml.color import RGBColor
from pptx.util import Inches, Pt


ROOT = Path.cwd()
SRC_DIR = ROOT / "交付文件夹" / "05_PPT与作图提示词" / "GPTImage2生成PPT页面"
ELEMENT_DIR = ROOT / "交付文件夹" / "05_PPT与作图提示词" / "PPT元素拆解素材"
OUT = ROOT / "交付文件夹" / "05_PPT与作图提示词" / "数据可视化答辩PPT_图片元素拆解可编辑版.pptx"
MANIFEST = ELEMENT_DIR / "素材拆解说明.md"

SLIDE_W, SLIDE_H = 13.333, 7.5
BLUE = RGBColor(29, 53, 87)
WHITE = RGBColor(255, 255, 255)
GRAY = RGBColor(107, 114, 128)

SLIDES = [
    ("01_封面.png", "全球 CO2 排放、经济发展与人口规模关系可视化分析"),
    ("02_背景现状.png", "背景/现状"),
    ("03_研究意义.png", "研究意义"),
    ("04_数据来源字段.png", "数据来源与字段"),
    ("05_技术路线.png", "技术路线"),
    ("06_长期趋势分析.png", "长期趋势分析"),
    ("07_GDP与排放关系.png", "GDP 与人均排放关系"),
    ("08_地区经济分组差异.png", "地区与经济分组差异"),
    ("09_排名与人口规模.png", "排名与人口规模"),
    ("10_二维矩阵与三维曲面.png", "二维矩阵与三维曲面"),
    ("11_空间分布视角.png", "空间分布视角"),
    ("12_三维多变量视角.png", "三维多变量视角"),
    ("13_方法体系与可复现性.png", "方法体系与可复现性"),
    ("14_结论与展望.png", "主要结论与展望"),
    ("15_参考文献与致谢.png", "参考文献与致谢"),
]


def add_text(slide, text: str, x: float, y: float, w: float, h: float, size: float, color=BLUE, bold=True, align=PP_ALIGN.LEFT):
    box = slide.shapes.add_textbox(Inches(x), Inches(y), Inches(w), Inches(h))
    tf = box.text_frame
    tf.clear()
    tf.word_wrap = True
    tf.vertical_anchor = MSO_ANCHOR.TOP
    p = tf.paragraphs[0]
    p.alignment = align
    run = p.add_run()
    run.text = text
    run.font.name = "Microsoft YaHei"
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.color.rgb = color
    return box


def crop_grid(src: Path, out_dir: Path, rows: int = 4, cols: int = 4) -> list[tuple[Path, float, float, float, float]]:
    out_dir.mkdir(parents=True, exist_ok=True)
    img = Image.open(src).convert("RGB")
    width, height = img.size
    crops = []
    for r in range(rows):
        for c in range(cols):
            left = round(c * width / cols)
            top = round(r * height / rows)
            right = round((c + 1) * width / cols)
            bottom = round((r + 1) * height / rows)
            crop = img.crop((left, top, right, bottom))
            path = out_dir / f"r{r+1}_c{c+1}.png"
            crop.save(path)
            x = left / width * SLIDE_W
            y = top / height * SLIDE_H
            w = (right - left) / width * SLIDE_W
            h = (bottom - top) / height * SLIDE_H
            crops.append((path, x, y, w, h))
    return crops


def build() -> None:
    ELEMENT_DIR.mkdir(parents=True, exist_ok=True)
    prs = Presentation()
    prs.slide_width = Inches(SLIDE_W)
    prs.slide_height = Inches(SLIDE_H)
    blank = prs.slide_layouts[6]

    manifest_lines = [
        "# PPT 元素拆解说明",
        "",
        "本文件夹将 15 张 GPT Image 2 生成的 PPT 页面按 4×4 网格拆解为独立 PNG 元素。最终 PPT 并未把原图作为整页背景，而是将每页拆分后的 PNG 元素逐块放回页面，并叠加可编辑标题与页码文本框。",
        "",
        "说明：复杂 AI 页面中的大量细节、照片背景和模拟图表以 PNG 素材块保留，标题和页码另做可编辑文本层。后续可在 PowerPoint 中单独移动、替换、删除每个 PNG 块或编辑文字。",
        "",
    ]

    for idx, (filename, title) in enumerate(SLIDES, start=1):
        src = SRC_DIR / filename
        if not src.exists():
            raise FileNotFoundError(src)
        slide_dir = ELEMENT_DIR / f"{idx:02d}_{title}"
        crops = crop_grid(src, slide_dir)

        slide = prs.slides.add_slide(blank)
        for path, x, y, w, h in crops:
            slide.shapes.add_picture(str(path), Inches(x), Inches(y), width=Inches(w), height=Inches(h))

        # Editable overlay: title and page number. Keep it subtle so it aligns with the reference layout.
        if idx == 1:
            add_text(slide, title, 0.62, 1.25, 6.6, 1.15, 25, WHITE, True)
        else:
            add_text(slide, title, 0.55, 0.28, 7.8, 0.45, 22, BLUE, True)
        add_text(slide, f"{idx:02d}/15", 12.05, 7.05, 0.8, 0.2, 9, GRAY, False, PP_ALIGN.RIGHT)

        manifest_lines.append(f"## 第 {idx} 页 {title}")
        manifest_lines.append("")
        manifest_lines.append(f"- 原始图片：`{filename}`")
        manifest_lines.append(f"- 拆解素材目录：`{slide_dir.relative_to(ELEMENT_DIR)}`")
        manifest_lines.append("- 拆解方式：4 行 × 4 列，共 16 个 PNG 元素。")
        manifest_lines.append("- 可编辑层：标题文本框、页码文本框。")
        manifest_lines.append("")

    OUT.parent.mkdir(parents=True, exist_ok=True)
    prs.save(OUT)
    MANIFEST.write_text("\n".join(manifest_lines), encoding="utf-8")
    print(f"saved: {OUT}")
    print(f"elements: {ELEMENT_DIR}")
    print(f"manifest: {MANIFEST}")


if __name__ == "__main__":
    build()
