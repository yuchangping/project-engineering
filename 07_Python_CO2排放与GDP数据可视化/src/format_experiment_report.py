from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.oxml.ns import qn
from docx.shared import Pt


DOCX_PATH = Path("docs") / "数据可视化实验报告.docx"
FORMATTED_DOCX_PATH = Path("docs") / "数据可视化实验报告_格式调整版.docx"
TIMES_DOCX_PATH = Path("docs") / "数据可视化实验报告_格式调整版_Times.docx"
MD_PATH = Path("docs") / "数据可视化实验报告.md"

LEVEL_1_HEADINGS = [
    "选题背景与意义",
    "与课程相关的知识点",
    "实验目的",
    "实验内容",
    "实验方法与步骤",
    "实验结果",
    "结果与讨论",
    "总结",
    "参考文献",
]

CN_NUMBERS = ["一", "二", "三", "四", "五", "六", "七", "八", "九", "十"]


def set_run_font(run, east_asia_font: str, size_pt: float, bold: bool = False, latin_font: str = "Times New Roman") -> None:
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


def normalize_heading(text: str) -> str:
    text = text.strip()
    for num in CN_NUMBERS:
        prefix = f"{num}、"
        if text.startswith(prefix):
            return text[len(prefix) :].strip()
    return text


def format_docx() -> None:
    source_path = FORMATTED_DOCX_PATH if FORMATTED_DOCX_PATH.exists() else DOCX_PATH
    doc = Document(str(source_path))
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
            continue

        if raw.startswith("（") and raw.endswith("）") and len(raw) <= 30:
            set_paragraph_font(paragraph, "宋体", 12, True)
            continue

        set_paragraph_font(paragraph, "宋体", 12, False)

    for table in doc.tables:
        for row in table.rows:
            for cell in row.cells:
                for paragraph in cell.paragraphs:
                    set_paragraph_font(paragraph, "宋体", 12, False)

    try:
        doc.save(str(DOCX_PATH))
        print(f"formatted: {DOCX_PATH}")
    except PermissionError:
        try:
            doc.save(str(FORMATTED_DOCX_PATH))
            print(f"original is locked, saved formatted copy: {FORMATTED_DOCX_PATH}")
        except PermissionError:
            doc.save(str(TIMES_DOCX_PATH))
            print(f"original copies are locked, saved Times copy: {TIMES_DOCX_PATH}")


def format_md() -> None:
    text = MD_PATH.read_text(encoding="utf-8")
    for index, heading in enumerate(LEVEL_1_HEADINGS):
        numbered = f"{CN_NUMBERS[index]}、{heading}"
        text = text.replace(f"## {heading}", f"## {numbered}")
        text = text.replace(f"## {numbered}", f"## {numbered}")
    MD_PATH.write_text(text, encoding="utf-8")
    print(f"formatted: {MD_PATH}")


def main() -> None:
    format_docx()
    format_md()


if __name__ == "__main__":
    main()
