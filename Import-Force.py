"""Import Tekken Force rules from the supplied Expanded tree and SLUS-00402 disc.

Run with Python 3.9+ and an optional path to the Expanded installation.
Use --check to compare the existing generated headers without writing it.
"""

import argparse
import hashlib
import json
from pathlib import Path
import re
import struct


DEFAULT_ROOT = Path(r"C:\Games\tekken3-expanded-1.6.0")
HEADER = Path(__file__).resolve().parent / "port/src/runtime/kernel/classic_scripts.h"
CUES = HEADER.with_name("classic_cues.h")
AI = HEADER.with_name("classic_ai_data.h")
EXE_SHA256 = "fbda8b68e5799dbef4af39a161783bc670c15b0aa0e87dce65e210717da19b8c"
# game.toml [prepare_disc] identifies this layout. Other regions may have
# different sectors even when the functions have the same RAM addresses.
TRACK_SHA1 = "68f32a8657376cb4d4504c160fd5e8ae4a4f18d6"
OVERLAY_BASE = 0x800B0548
# (raw sector, offset in the sector's data, record count incl. end marker)
SCRIPTS = ((253781, 1300, 83), (253879, 1712, 102),
           (253957, 160, 23), (253984, 600, 40))


def payload(track, sector, offset, size):
    """Read contiguous game data across Mode 2 Form 1 sector boundaries."""
    result = bytearray()
    while size:
        take = min(size, 2048 - offset)
        track.seek(sector * 2352 + 24 + offset)
        result.extend(track.read(take))
        sector, offset, size = sector + 1, 0, size - take
    return result


def read_tables(root):
    with (root / "disc/Tekken 3 (USA) (Track 1).bin").open("rb") as track:
        digest = hashlib.sha1()
        for chunk in iter(lambda: track.read(1024 * 1024), b""):
            digest.update(chunk)
        if digest.hexdigest() != TRACK_SHA1:
            raise ValueError("Expected the US Track 1 layout from game.toml, got SHA1 "
                             + digest.hexdigest())
        overlay = payload(track, 251497, 0, 0x800B6588 - OVERLAY_BASE)
        scripts = []
        # Interpreter 800B1364..800B15BC reads records sequentially. Preserve
        # equal positions and the late, smaller pickup threshold on Darkness.
        for sector, offset, count in SCRIPTS:
            rows = []
            raw = payload(track, sector, offset, count * 20)
            for x, kind, dx, y, z, pad, arg, variant, tail in struct.iter_unpack("<i8h", raw):
                if y or pad or tail or kind not in (0, 1, 2, 3, 4, 6, 7):
                    raise ValueError(f"Unrecognized Force event in sector {sector} at {x}")
                rows.append((x, kind, dx, z, arg, variant))
            if rows[-2][:2] != (30720, 6) or rows[-1][:2] != (32768, 7):
                raise ValueError(f"Missing Force stage terminator in sector {sector}")
            scripts.append(rows)
    return overlay, scripts


def expanded_routes(root):
    text = (root / "src/tekken3_ttt1_combat.c").read_text(encoding="utf-8")
    body = text.split("force_routes[]={", 1)[1].split("};", 1)[0]
    routes = {}
    for line in body.splitlines():
        fields = re.findall(r'"([a-z0-9_]+)"', line)
        if fields:
            guest, *route = fields
            routes[guest] = route
    if len(routes) != 18:
        raise ValueError("Unexpected Expanded guest route table")
    for path in sorted((root / "dr").glob("*/moveset/engine.json")):
        route = json.loads(path.read_text(encoding="utf-8")).get("force")
        if route:
            routes[path.parents[1].name] = route
    for key, route in routes.items():
        if len(route) != 4 or not all(re.fullmatch("[a-z0-9_]+", v) for v in [key, *route]):
            raise ValueError(f"Invalid guest route for {key}")
    return routes


def names(root):
    text = (root / "src/tekken3_t3_roster.h").read_text(encoding="utf-8")
    pairs = re.findall(r'^\s*[FN]\(\s*(\d+),\s*\w+,\s*"([a-z0-9_]+)"', text, re.M)
    if [int(i) for i, _ in pairs] != list(range(21)):
        raise ValueError("Unexpected Expanded roster")
    return [key for _, key in pairs] + ["crow", ""]


def braces(values):
    return "{" + ", ".join(map(str, values)) + "}"


def jab_powers(root, fighter):
    """Read neutral LP and forward LP from the installed Expanded JMV v4 graph."""
    path = root / "build-release/mods/ttt1" / f"{fighter}-TTT1-combat.jmv"
    if not path.is_file():
        return (0, 0)  # Optional pack. Retain native power.
    if path.stat().st_size > 16 * 1024 * 1024:
        raise ValueError(f"Oversized combat pack for {fighter}")
    data = path.read_bytes()
    # See load_combat() in Expanded src/tekken3_ttt1_combat.c. Each
    # 16-byte directory entry ends with its count of 12-byte cancels.
    magic, version, size, count, neutral, _, _, records = struct.unpack_from("<8I", data)
    if (magic != 0x314D554A or version != 4 or size != len(data) or neutral >= count
            or records != 32 + count * 16 or records + count * 56 > size):
        raise ValueError(f"Unexpected combat pack for {fighter}")
    size = struct.unpack_from("<I", data, 32 + neutral * 16 + 12)[0]
    first = struct.unpack_from("<I", data, records + neutral * 56 + 12)[0]
    if size > 4096 or first + size * 12 > len(data):
        raise ValueError(f"Bad neutral cancel list for {fighter}")
    powers = {0x0201: set(), 0x0401: set()}
    for offset in range(first, first + size * 12, 12):
        command, condition, _, dest = struct.unpack_from("<4H", data, offset)
        if not condition and command in powers and 8192 <= dest < 8192 + count:
            row = records + (dest - 8192) * 56
            power = struct.unpack_from("<H", data, row + 20)[0] & 0x3FFF
            powers[command].add(power)
    return tuple(next(iter(values)) if len(values) == 1 else 0 for values in powers.values())


def generate(root, overlay, scripts, exe):

    def read(address, fmt):
        return struct.unpack_from("<" + fmt, overlay, address - OVERLAY_BASE)

    def label(address):
        return overlay[address - OVERLAY_BASE:].split(b"\0", 1)[0].decode("ascii").strip()

    def array(name, rows):
        out.append("inline constexpr " + name + " = {")
        out.extend("    " + braces(row) + "," for row in rows)
        out.append("};")

    def ints(name, values):
        out.append(f"inline constexpr int {name}[] = {braces(values)};")

    out = [
        "// Generated by ClassicForce/Import-Force.py from SLUS-00402 and Expanded.",
        "// US Track 1 SHA1 " + TRACK_SHA1,
        "#pragma once", "", "namespace tekken_force::classic {",
        "struct Event { int x, type, dx, z, arg, variant; };",
        "struct Spawn { int model, rank; };",
        "struct Boss { int fighter, costume; };",
        "struct GuestRoute { const char* guest; const char* boss[4]; };", "",
    ]
    for i, rows in enumerate(scripts):
        array(f"Event script{i}[]", rows)
    out.append("inline constexpr const Event* scripts[] = {script0, script1, script2, script3};")
    ints("counts", map(len, scripts))
    out.append("// Spawn pool for type 2. Model 99 terminates the sequence.")
    array("Spawn spawns[]", (read(OVERLAY_BASE + 6 * i, "hh") for i in range(49)))
    array("int hp[5][5]", ([n >> 16 for n in read(0x800B0684 + i * 20, "5I")] for i in range(5)))
    ints("koSeconds", (read(0x800B0672 + i * 4, "H")[0] for i in range(5)))
    ints("hurtPercent", struct.unpack_from("<14h", exe, 0x8001DEEC - 0x8000F800))
    ints("xiaoyuJab", jab_powers(root, "Xiaoyu"))
    ints("junJab", jab_powers(root, "Jun"))
    out.append("// Boss time targets for carry-over. The run clock is separate.")
    ints("stageSeconds", (n // 60 for n in read(0x800B06F4, "5I")))
    ints("stageBonus", read(0x800B0708, "5I"))
    stages = [" ".join(label(ptr) for ptr in read(0x800B6558 + i * 8, "II")).strip()
              for i in range(5)]
    out.append("inline constexpr const char* stageNames[] = " + braces(map(json.dumps, stages)) + ";")
    out.append("inline constexpr const char* fighterNames[] = " + braces(map(json.dumps, names(root))) + ";")
    out.append("// Route index = T3 fighter ID * 4 + outfit. -1 uses the default outfit.")
    routes = []
    for ptr in read(0x800B6378, "92I"):
        if not (0x800B071C <= ptr < 0x800B088C and (ptr - 0x800B071C) % 16 == 0):
            raise ValueError(f"Unknown boss route at {ptr:#x}")
        routes.append([braces(read(ptr + i * 4, "hh")) for i in range(4)])
    array("Boss bosses[92][4]", routes)
    array("GuestRoute guestRoutes[]", ((json.dumps(key), braces(map(json.dumps, route)))
                                         for key, route in expanded_routes(root).items()))
    out.append("}  // namespace tekken_force::classic")
    return ("\n".join(out) + "\n").encode("ascii")


def decode_adpcm(data):
    """PSX SPU mono decoder, following Expanded src/tekken3_select_name.c."""
    filters = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
    samples = []
    last = older = 0
    for block in range(0, len(data), 16):
        pred, shift = divmod(data[block], 16)
        if pred >= len(filters) or shift > 12:
            raise ValueError("Invalid SPU block in Force effect")
        a, b = filters[pred]
        for packed in data[block + 2:block + 16]:
            for nibble in (packed & 15, packed >> 4):
                sample = ((nibble ^ 8) - 8) << (12 - shift)
                sample += (last * a + older * b + 32) >> 6
                older, last = last, max(-32768, min(32767, sample))
                samples.append(last)
        if data[block + 1] & 1:
            return samples
    raise ValueError("Missing SPU end flag in Force effect")


def generate_ai(overlay, exe):
    """Read Force's CPU rows, partner locks and Crow's distance classes."""
    def cpu(address, fmt):
        return struct.unpack_from("<" + fmt, exe, address - 0x8000F800)

    # 800B5C2C chooses the regular CPU stage index by chapter. The last
    # entry shares the Fortress row. Validate the instructions we read.
    indices = []
    for handler in struct.unpack_from("<5I", overlay, 0x800B0A48 - OVERLAY_BASE):
        op, = struct.unpack_from("<I", overlay, handler + 4 - OVERLAY_BASE)
        if op == 0xA040E211:  # store zero at 800AE211
            indices.append(0)
        elif op >> 16 == 0x2402 and op & 0xFFFF < 10:
            indices.append(op & 0xFFFF)
        else:
            raise ValueError(f"Unexpected CPU stage selector at {handler:#x}")

    out = [
        "// Generated locally from SLUS-00402 by Import-Force.py.",
        "#pragma once", "", "namespace tekken_force::classic {",
        "struct CpuPace { unsigned index, base, delay[4], partnerDelay, partnerHold, offTarget; };",
        "inline constexpr CpuPace cpuRows[3][5] = {",
    ]
    for level in range(3):
        out.append("    {")
        for index in indices:
            # 80061488 copies a 110-byte row to AI state +568. 80058958
            # takes the signed halfword at +572 and one of +574..580.
            base, *delay = cpu(0x800231AC + (level * 10 + index) * 110 + 4, "5h")
            # 8006178C caps only the independent partner table at row 3.
            locks = cpu(0x80022FA4 + 30 * level + min(index, 3) * 6, "3h")
            if min([base, *delay, *locks]) < 0 or locks[2] > 4096:
                raise ValueError("Invalid Force CPU row")
            out.append("        " + braces([index, base, braces(delay), *locks]) + ",")
        out.append("    },")
    # 800616C4 copies the actor's range record. 80059EF0 subtracts
    # 128 from separation before the first comparison.
    bands = cpu(0x80098260 + 21 * 12, "3h")
    out.extend(["};", "inline constexpr unsigned crowRanges[] = " +
                braces(n + 128 for n in bands) + ";", "} // namespace tekken_force::classic"])
    return ("\n".join(out) + "\n").encode("ascii")


def generate_cues(exe):
    """Only the pickup, delayed voice and five spoken countdown effects."""
    # 80074E28 loads the two VAB headers and bodies. File offsets are
    # RAM address minus 8000F800 for this PS-X EXE.
    banks = ((0x25850, 0xD366C), (0x26A70, 0x11001C))
    # 800B40D8 and 800B41E4 issue the pickup codes. 800B25A0..2618 reads
    # the five spoken digits in ascending order from 8009705A.
    countdown = struct.unpack_from("<5H", exe, 0x9705A - 0xF800)
    out = [
        "// Generated from local SLUS-00402 by ClassicForce/Import-Force.py.",
        "// Force pickup, digits 1..5 and delayed pickup voice. Mono PCM.",
        "#pragma once", "#include <cstdint>", "",
        "namespace tekken_force::classic::sound {",
        "struct Clip { const std::int16_t* pcm; unsigned size; double rate; float gain; };",
    ]
    table = []
    for i, code in enumerate((0x4E6A, *countdown, 0x87C0)):
        # 800753BC decodes the bank, program, tone and volume from the code.
        head, body = banks[(code >> 14) - 1]
        head -= 0xF800
        body -= 0xF800
        program, tone = (code >> 4) & 3, code & 15
        record = head + 0x820 + 512 * program + 32 * tone
        sample_id = struct.unpack_from("<H", exe, record + 22)[0]
        program_count, _, count = struct.unpack_from("<3H", exe, head + 0x12)
        sizes = struct.unpack_from(f"<{count + 1}H", exe, head + 0x820 + 512 * program_count)
        start = body + sum(sizes[1:sample_id]) * 8
        pcm = decode_adpcm(exe[start:start + sizes[sample_id] * 8])
        rate = 44100 * 2 ** ((60 + tone - exe[record + 4] + exe[record + 5] / 128) / 12)
        level = exe[0x278FC - 0xF800 + ((code >> 6) & 15)]
        gain = level * exe[head + 0x18] * exe[head + 0x21 + 16 * program] * exe[record + 2] / 127**4
        out.append(f"inline constexpr std::int16_t pcm{i}[] = {{ // sound {code:#06x}")
        for j in range(0, len(pcm), 20):
            out.append("    " + ", ".join(map(str, pcm[j:j + 20])) + ",")
        out.append("};")
        table.append(f"    {{pcm{i}, {len(pcm)}, {rate:.8f}, {gain:.8f}f}},")
    out.extend(["inline constexpr Clip clips[] = {", *table, "};",
                "} // namespace tekken_force::classic::sound"])
    return ("\n".join(out) + "\n").encode("ascii")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path, nargs="?", default=DEFAULT_ROOT)
    parser.add_argument("--check", action="store_true", help="verify all generated headers without writing")
    args = parser.parse_args()
    try:
        exe = (args.root / "disc/SLUS_004.02").read_bytes()
        if hashlib.sha256(exe).hexdigest() != EXE_SHA256:
            raise ValueError("Expected the SLUS-00402 executable listed in tools/bns_tool.py")
        overlay, scripts = read_tables(args.root)
        for path, data in ((HEADER, generate(args.root, overlay, scripts, exe)),
                           (CUES, generate_cues(exe)), (AI, generate_ai(overlay, exe))):
            if not path.exists() or path.read_bytes() != data:
                if args.check:
                    parser.error(f"{path.name} differs from the installed Expanded files.")
                path.write_bytes(data)
            print("Verified", path)
    except (OSError, ValueError, IndexError, struct.error) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
