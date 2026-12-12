#!/usr/bin/env python3
"""Write RetailPrefetch.txt from Hearth & Home's generated world SQL.

The SQL file is mod-hearth-and-home/data/sql/db-world/2026_12_09_01_hh_housing_world.sql.
Only retail FileDataIDs become entries; Hearth & Home's own display rows (GoDisplayBit) are local MPQ art.
"""
import re
import sys


def split_tuple(text):
    out, cur, quote, escape = [], [], False, False
    for ch in text:
        if escape:
            cur.append(ch)
            escape = False
        elif ch == "\\":
            cur.append(ch)
            escape = True
        elif ch == "'":
            quote = not quote
            cur.append(ch)
        elif ch == "," and not quote:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur).strip())
    return out


def value(token):
    token = token.strip()
    if token.startswith("'") and token.endswith("'"):
        return token[1:-1].replace("\\\\", "\\").replace("\\'", "'")
    try:
        return int(token)
    except ValueError:
        try:
            return float(token)
        except ValueError:
            return None


def rows(text, table):
    pattern = r"INSERT INTO `%s`.*?VALUES \((.*?)\);" % re.escape(table)
    return [[value(v) for v in split_tuple(m.group(1))] for m in re.finditer(pattern, text, re.S)]


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: make_housing_prefetch.py <housing_world.sql> <RetailPrefetch.txt>")
    text = open(sys.argv[1], encoding="utf-8", errors="ignore").read()

    display = {}
    for row in rows(text, "gameobjectdisplayinfo_dbc"):
        if len(row) >= 2 and isinstance(row[0], int) and isinstance(row[1], str):
            found = re.search(r"(\d+)\.(m2|wmo)", row[1], re.I)
            if found:
                display[row[0]] = (int(found.group(1)), found.group(2).lower())

    templates = {row[0]: row[2] for row in rows(text, "gameobject_template")
                 if len(row) >= 3 and isinstance(row[0], int) and isinstance(row[2], int)}
    fids = {}

    def add(fdid, kind):
        if fdid:
            fids.setdefault(fdid, kind)

    for row in rows(text, "housing_decor_catalog"):
        if len(row) >= 2 and isinstance(row[1], int):
            fdid = row[1]
            if fdid & 0x20000000 and not (fdid & 0x80000000):
                continue  # Hearth & Home display row, not a retail FileDataID
            if fdid & 0x40000000 and not (fdid & 0x80000000):
                continue  # Esteria-made model
            add(fdid & 0x7FFFFFFF, "wmo" if fdid & 0x80000000 else "m2")

    def add_go(entry):
        if isinstance(entry, int) and entry in templates and templates[entry] in display:
            add(*display[templates[entry]])

    for row in rows(text, "housing_room_kit"):
        for index in (7, 8, 9, 11, 12):
            if len(row) > index:
                add_go(row[index])
    for row in rows(text, "housing_room_kit_theme"):
        for index in (3, 4, 5, 6, 7):
            if len(row) > index:
                add_go(row[index])
    for row in rows(text, "housing_room_stairs"):
        if len(row) > 4:
            add_go(row[4])
    for row in rows(text, "housing_exterior_piece"):
        if len(row) > 2:
            add_go(row[2])
    for row in rows(text, "housing_exterior_fixture"):
        if len(row) > 6:
            add_go(row[6])

    lines = [
        "# Hearth & Home retail housing (generated from housing_world.sql)",
        "# One retail path per line; /retailPrefetch fetches it with skins, animations, textures and WMO groups.",
    ]
    lines += [f"retail/{fdid}.{kind}" for fdid, kind in sorted(fids.items())]
    with open(sys.argv[2], "w", encoding="utf-8", newline="\n") as out:
        out.write("\n".join(lines) + "\n")
    print(f"{len(fids)} housing FileDataIDs -> {sys.argv[2]}")


if __name__ == "__main__":
    main()
