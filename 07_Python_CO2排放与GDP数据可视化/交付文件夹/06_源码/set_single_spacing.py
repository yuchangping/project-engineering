from __future__ import annotations

from pathlib import Path

from docx import Document
from docx.enum.text import WD_LINE_SPACING


def set_single_spacing(paragraph) -> None:
    paragraph.paragraph_format.line_spacing_rule = WD_LINE_SPACING.SINGLE
    paragraph.paragraph_format.line_spacing = 1


def main() -> None:
    docs_dir = Path("docs")
    candidates = sorted(
        [p for p in docs_dir.glob("*.docx") if "Times" in p.name and "单倍行距" not in p.name],
        key=lambda p: p.stat().st_mtime,
        reverse=True,
    )
    if not candidates:
        raise FileNotFoundError("No Times-formatted experiment report found.")

    source = candidates[0]
    target = source.with_name(f"{source.stem}_单倍行距{source.suffix}")

    doc = Document(str(source))
    for paragraph in doc.paragraphs:
        set_single_spacing(paragraph)

    for table in doc.tables:
        for row in table.rows:
            for cell in row.cells:
                for paragraph in cell.paragraphs:
                    set_single_spacing(paragraph)

    try:
        doc.save(str(target))
    except PermissionError:
        fallback = source.with_name(f"{source.stem}_单倍行距_新版{source.suffix}")
        doc.save(str(fallback))
        target = fallback

    print(f"single spacing saved: {target}")


if __name__ == "__main__":
    main()
