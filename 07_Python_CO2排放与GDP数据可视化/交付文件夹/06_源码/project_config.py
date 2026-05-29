from __future__ import annotations

from pathlib import Path


ROOT_DIR = Path(__file__).resolve().parents[1]
DATA_DIR = ROOT_DIR / "data"
RAW_DIR = DATA_DIR / "raw"
PROCESSED_DIR = DATA_DIR / "processed"
OUTPUT_DIR = ROOT_DIR / "outputs"
FIGURES_DIR = OUTPUT_DIR / "figures"
DOCS_DIR = ROOT_DIR / "docs"

RAW_DATA_URL = "https://ourworldindata.org/grapher/co2-emissions-vs-gdp.csv"
METADATA_URL = "https://ourworldindata.org/grapher/co2-emissions-vs-gdp.metadata.json"

RAW_DATA_FILE = RAW_DIR / "co2_emissions_vs_gdp.csv"
METADATA_FILE = RAW_DIR / "co2_emissions_vs_gdp.metadata.json"
CLEAN_DATA_FILE = PROCESSED_DIR / "co2_clean.csv"
SUMMARY_BY_REGION_FILE = PROCESSED_DIR / "summary_by_region.csv"
TOP_EMITTERS_FILE = PROCESSED_DIR / "top_emitters_latest.csv"
REPRESENTATIVE_COUNTRIES_FILE = PROCESSED_DIR / "representative_countries_latest.csv"

PROGRESS_DOCX = DOCS_DIR / "阶段执行进度记录.docx"
CHECKLIST_MD = DOCS_DIR / "报告材料检查清单.md"

REPRESENTATIVE_COUNTRIES = [
    "China",
    "United States",
    "India",
    "Germany",
    "Japan",
    "United Kingdom",
    "France",
]


def ensure_directories() -> None:
    for path in [RAW_DIR, PROCESSED_DIR, FIGURES_DIR, DOCS_DIR]:
        path.mkdir(parents=True, exist_ok=True)
