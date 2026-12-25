#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Validate every runtime catalog against source English."""
from collections import Counter
from pathlib import Path
import re
import sys

KEY = re.compile(r"^[a-z][a-z0-9_]*$")
PLACEHOLDER = re.compile(r"\{[^}]*\}")
LIMIT = re.compile(r"^#@\s*max\s+(\d+)\s*$")
LANGUAGES = ("en", "de", "es", "fr", "it", "ja", "zh", "cs", "pt", "ko", "pl", "ru", "zh-TW")
HERE = Path(__file__).resolve().parents[1] / "text"
ENGLISH = HERE / "en.txt"


def parse(path):
    texts, limits, directives = {}, {}, []
    limit = 120
    for line_no, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw.strip()
        where = f"{path}:{line_no}"
        match = LIMIT.fullmatch(line)
        if match:
            limit = int(match.group(1))
            directives.append((len(texts), limit))
        elif line and not line.startswith("#"):
            key, sep, value = line.partition("=")
            key, value = key.strip(), value.strip()
            if not sep or not KEY.fullmatch(key) or not value or key in texts:
                raise ValueError(f"{where}: missing/duplicate key or empty value")
            if any(ord(c) < 0x20 or 0x7f <= ord(c) < 0xa0 for c in value):
                raise ValueError(f"{where}: control character")
            if any(p not in ("{1}", "{2}") for p in PLACEHOLDER.findall(value)):
                raise ValueError(f"{where}: invalid placeholder")
            if len(value.encode("utf-8")) > limit:
                raise ValueError(f"{where}: {key} exceeds {limit} UTF-8 bytes")
            texts[key], limits[key] = value, limit
    return texts, limits, directives


def main():
    english, limits, directives = parse(ENGLISH)
    if {p.stem for p in HERE.glob("*.txt")} != set(LANGUAGES):
        raise ValueError("unexpected runtime locale catalog set")
    print(f"en: {len(english)} source keys")
    for code in LANGUAGES:
        if code == "en":
            continue
        file = HERE / f"{code}.txt"
        translations, other_limits, other_directives = parse(file)
        if list(translations) != list(english):
            raise ValueError(f"{code}: key set/order differs from English")
        if (other_limits, other_directives) != (limits, directives):
            raise ValueError(f"{code}: max directives differ from English")
        for key in english:
            expected = Counter(PLACEHOLDER.findall(english[key]))
            actual = Counter(PLACEHOLDER.findall(translations[key]))
            if expected != actual:
                raise ValueError(f"{code}: {key} needs {expected}")
        unchanged = [key for key, text in translations.items() if text == english[key]]
        print(f"{code}: {len(translations)}/{len(english)} keys, directives, placeholders, UTF-8 byte limits OK")
        print(f"  identical wording (review for legitimate names/units/shared terms): {', '.join(unchanged)}")
    print("All runtime catalogs passed structural validation. This is not language, font, or device acceptance.")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        sys.exit(str(exc))
