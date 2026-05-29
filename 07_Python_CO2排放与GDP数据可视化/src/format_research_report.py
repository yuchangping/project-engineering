from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_LINE_SPACING
from docx.oxml.ns import qn
from docx.shared import Pt


SOURCE_DOCX = Path("docs") / "数据可视化调研报告.docx"
TARGET_DOCX = Path("docs") / "数据可视化调研报告_格式调整版_Times_单倍行距.docx"
MD_PATH = Path("docs") / "数据可视化调研报告.md"

LEVEL_1_HEADINGS = [
    "调研背景",
    "国内外数据与工具调研",
    "数据集调研",
    "可视化方法调研",
    "实施方案",
    "调研结论",
    "参考文献",
]

CN_NUMBERS = ["一", "二", "三", "四", "五", "六", "七", "八", "九", "十"]


def set_run_font(run, east_asia_font: str, size_pt: float, bold: bool = False) -> None:
    latin_font = "Times New Roman"
    run.font.name = latin_font
    run.font.size = Pt(size_pt)
    run.bold = bold
    r_pr = run._element.get_or_add_rPr()
    r_fonts = r_pr.get_or_add_rFonts()
    r_fonts.set(qn("w:eastAsia"), east_asia_font)
    r_fonts.set(qn("w:ascii"), latin_font)
    r_fonts.set(qn("w:hAnsi"), latin_font)
    r_fonts.set(qn("w:cs"), latin_font)


def set_paragraph_font(paragraph, east_asia_font: str, size_pt: float, bold: bool = False) -> None:
    if not paragraph.runs:
        paragraph.add_run("")
    for run in paragraph.runs:
        set_run_font(run, east_asia_font, size_pt, bold)
    paragraph.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    paragraph.paragraph_format.line_spacing = 1


def normalize_heading(text: str) -> str:
    text = text.strip()
    for num in CN_NUMBERS:
        prefix = f"{num}、"
        if text.startswith(prefix):
            return text[len(prefix) :].strip()
    return text


def format_docx() -> None:
    doc = Document(str(SOURCE_DOCX))
    heading_map = {
        heading: f"{CN_NUMBERS[index]}、{heading}"
        for index, heading in enumerate(LEVEL_1_HEADINGS)
    }

    for paragraph in doc.paragraphs:
        raw = paragraph.text.strip()
        if not raw:
            continue

        normalized = normalize_heading(raw)
        if normalized in heading_map:
            paragraph.clear()
            run = paragraph.add_run(heading_map[normalized])
            set_run_font(run, "黑体", 16, True)
            paragraph.paragraph_format.space_before = Pt(12)
            paragraph.paragraph_format.space_after = Pt(6)
            paragraph.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
            paragraph.paragraph_format.line_spacing = 1
            continue

        set_paragraph_font(paragraph, "宋体", 12, False)

    for table in doc.tables:
        for row in table.rows:
            for cell in row.cells:
                for paragraph in cell.paragraphs:
                    set_paragraph_font(paragraph, "宋体", 12, False)

    try:
        doc.save(str(TARGET_DOCX))
    except PermissionError:
        fallback = TARGET_DOCX.with_name(f"{TARGET_DOCX.stem}_新版{TARGET_DOCX.suffix}")
        doc.save(str(fallback))
        print(f"target locked, saved: {fallback}")
        return

    print(f"formatted: {TARGET_DOCX}")


def format_md() -> None:
    if not MD_PATH.exists():
        return
    text = MD_PATH.read_text(encoding="utf-8")
    for index, heading in enumerate(LEVEL_1_HEADINGS):
        numbered = f"{CN_NUMBERS[index]}、{heading}"
        text = text.replace(f"## {heading}", f"## {numbered}")
    MD_PATH.write_text(text, encoding="utf-8")
    print(f"formatted: {MD_PATH}")


def main() -> None:
    format_docx()
    format_md()


if __name__ == "__main__":
    main()
