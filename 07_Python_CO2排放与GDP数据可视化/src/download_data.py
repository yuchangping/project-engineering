from __future__ import annotations

import json
import urllib.request

import pandas as pd

from project_config import (
    METADATA_FILE,
    METADATA_URL,
    RAW_DATA_FILE,
    RAW_DATA_URL,
    ensure_directories,
)


def download(url: str, target) -> None:
    if target.exists() and target.stat().st_size > 0:
        print(f"exists: {target} ({target.stat().st_size} bytes)")
        return
    print(f"downloading: {url}")
    request = urllib.request.Request(
        url,
        headers={
            "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) Python data visualization coursework"
        },
    )
    with urllib.request.urlopen(request, timeout=60) as response:
        target.write_bytes(response.read())
    print(f"saved: {target} ({target.stat().st_size} bytes)")


def main() -> None:
    ensure_directories()
    download(RAW_DATA_URL, RAW_DATA_FILE)
    download(METADATA_URL, METADATA_FILE)

    df = pd.read_csv(RAW_DATA_FILE)
    required = {"Entity", "Code", "Year", "Per capita emissions", "GDP per capita", "Population"}
    missing = sorted(required - set(df.columns))
    if missing:
        raise ValueError(f"missing required columns: {missing}")

    print(f"raw shape: {df.shape}")
    print(f"year range: {int(df['Year'].min())}-{int(df['Year'].max())}")
    print(f"entities: {df['Entity'].nunique()}")
    with open(METADATA_FILE, "r", encoding="utf-8") as f:
        metadata = json.load(f)
    print(f"metadata keys: {sorted(metadata.keys())[:8]}")


if __name__ == "__main__":
    main()
