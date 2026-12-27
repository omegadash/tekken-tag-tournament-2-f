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
DEFAULT_GAME = Path(r"C:\Codex\M12-New-PC\Game")
TAG_MOVES_SHA256 = "620c148813b8642538e2455287c423ad516575794f12daedc8cb71709fee81d9"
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


def read_tables(root, exe):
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
        return overlay, scripts, move_blocks(track, exe)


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


def u32(data, off):
    return struct.unpack_from("<I", data, off)[0]


def move_blocks(track, exe):
    """US TEKKEN3.BNS entries 279 (shared) and 280 + key, including Crow."""
    blocks = {}
    for key in range(-1, 21):
        sector, size = struct.unpack_from("<II", exe, 0x14C00 + (280 + key) * 8)
        if size:
            blocks[key] = payload(track, 250156 + sector, 0, size)
    return blocks


def native_move(blocks, key, alias):
    # 8002BFE8 relocates move aliases. Read the original index directly.
    data = blocks[key]
    index = u32(data, u32(data, 12) + alias * 4)
    if index & 0x40000000:
        data, index = blocks[-1], index - 0x40000000
    return data, u32(data, 8) + index * 56


def animation_ticks(blocks, key, alias):
    """Frame count in the referenced animation, including shared motions."""
    data, row = native_move(blocks, key, alias)
    animation = u32(data, row)
    bank = blocks[-1] if animation & 0x40000000 else data
    offset = u32(bank, 28) + (animation & ~0x40000000)
    if offset >= len(bank) or not bank[offset]:
        raise ValueError(f"Invalid animation duration for {key}/{alias}")
    return bank[offset]


def native_attack(blocks, key, alias):
    data, row = native_move(blocks, key, alias)
    power = u32(data, row + 20) & 0x3FFF
    first, last = data[row + 45:row + 47]
    start = u32(data, 4) + u32(data, row + 12) * 12
    for off in range(start, start + 256 * 12, 12):
        if struct.unpack_from("<H", data, off)[0] == 0xC000:
            duration = animation_ticks(blocks, key, alias) if key == 20 else 0
            if key == 20 and alias == 3812:
                # The long kick enters its own return (3813) at the last hit frame.
                duration = last + animation_ticks(blocks, key, 3813)
            return alias, power, first, last, data[off + 9], duration
    raise ValueError(f"Missing recovery for move {key}/{alias}")


def guest_pack(root, fighter):
    path = root / "build-release/mods/ttt1" / f"{fighter}-TTT1-combat.jmv"
    if not path.is_file():
        return None
    if path.stat().st_size > 16 * 1024 * 1024:
        raise ValueError(f"Oversized combat pack for {fighter}")
    data = path.read_bytes()
    magic, version, size, count, neutral, _, _, records = struct.unpack_from("<8I", data)
    if (magic != 0x314D554A or version != 4 or size != len(data) or neutral >= count
            or records != 32 + count * 16 or records + count * 56 > size):
        raise ValueError(f"Unexpected combat pack for {fighter}")
    return data, count, neutral, records


def expanded_graph(blocks, exe, key, pack):
    """Unconditional 12-byte cancels. See Expanded tools/t5/t3_moveset.py
    and load_combat in src/tekken3_ttt1_combat.c. JMV aliases start at 8192.
    """
    def read(alias):
        if pack:
            data, count, _, records = pack
            index = alias - 8192
            row = records + index * 56
            start = u32(data, row + 12)
            length = u32(data, 32 + index * 16 + 12)
            if length > 4096 or start + length * 12 > len(data):
                raise ValueError(f"Invalid cancels for guest move {alias}")
        else:
            data, row = native_move(blocks, key, alias)
            start = u32(data, 4) + u32(data, row + 12) * 12
            length = 256

        def rows():
            for off in range(start, start + length * 12, 12):
                rule = struct.unpack_from("<4H4B", data, off)
                if rule[0] == 0xC000:
                    break
                if rule[0] == 0xC00C and not pack:
                    group = 0x80017C78 - 0x8000F800 + rule[3] * 12
                    for pos in range(group, group + rule[7] * 12, 12):
                        shared = struct.unpack_from("<4H4B", exe, pos)
                        if shared[0] == 0xC00D:
                            break
                        yield shared
                else:
                    yield rule

        edges = {}
        for cmd, cond, _, dest, *_ in rows():
            if pack:
                if cond or not 8192 <= dest < 8192 + count:
                    continue
            elif cond not in (0, key + 1, 0x6B) or dest >= 0xFB7:
                continue
            edges.setdefault(cmd, set()).add(dest)
        return (u32(data, row + 20) & 0xFFFF, u32(data, row + 8) & 0xFFFF,
                data[row + 45], edges)

    return (8192 + pack[2] if pack else 3), read


def tag_graph(data, base):
    """TU3 COM block. Main cancels and shared groups use 32-byte rows.
    Normalize buttons and direction bits to the PS1 command encoding.
    """
    def word(at):
        return struct.unpack_from(">I", data, at)[0]

    def half(at):
        return struct.unpack_from(">H", data, at)[0]

    def table(offset):
        return base + 0x20C + word(base + offset), word(base + offset + 4)

    moves, count = table(416)
    hits, hit_count = table(336)
    cancels, rules = table(368)
    shared, groups = table(376)

    def rows(index):
        for off in range(cancels + 32 * index, cancels + 32 * rules, 32):
            if word(off) == 0x8000:
                break
            if word(off) == 0x800B:
                start = half(off + 28)
                end = min(start + word(off + 24), groups)
                for pos in range(shared + 32 * start, shared + 32 * end, 32):
                    if word(pos) == 0x800C:
                        break
                    yield pos
            else:
                yield off

    def read(index):
        row = moves + index * 112
        edges = {}
        for off in rows(word(row + 20)):
            direction, buttons, condition = struct.unpack_from(">3I", data, off)
            dest = half(off + 28)
            if condition or dest >= count or direction > 0x3FE:
                continue
            if direction == buttons == 0:
                cmd = 0x10  # automatic follow-through
            elif 0x40000001 <= buttons <= 0x4000000F:
                cmd = direction << 4 | (buttons & 15)
            else:
                continue
            edges.setdefault(cmd, set()).add(dest)
        hit = word(row + 56)
        # Strike throws (e.g. the airborne catch from d/f+3+4) can
        # branch into victim-specific timed damage. Keep them native.
        direct = hit < hit_count and not (word(row + 16) & 0x400000)
        power = word(hits + hit * 12 + 4) if direct else 0
        at = base + 0x20C + word(row)
        name = data[at:data.index(b"\0", at)].decode("ascii")
        return power, half(row + 18), word(row + 100), edges, name

    return half(base + 138), read


# Game roster id -> (COM block ordinal, SLUS move key or Expanded pack).
# Ordinals differ from roster ids after Panda and in the DLC roster.
FIGHTERS = {
    0: (0, 0), 2: (2, 2), 3: (3, 3), 4: (4, 4), 5: (5, 5), 6: (6, 6),
    7: (7, 7), 9: (9, 9), 10: (10, 10), 11: (11, 11), 12: (12, 12),
    13: (13, 13), 14: (14, "Kazuya"), 15: (15, "Lee"), 19: (18, 16),
    20: (19, "Roger"), 21: (20, 17), 22: (21, "Wang"), 23: (22, "Ganryu"),
    25: (24, "Bruce"), 26: (25, "Baek"), 27: (26, "DevilJin"),
    30: (29, "Armorking"), 33: (33, 8), 41: (41, 14), 42: (42, "Jun"),
    43: (32, 11), 45: (44, "Kunimitsu"), 47: (46, 1), 50: (48, "Angel"),
    51: (49, "Michelle"), 52: (50, "Pjack"), 53: (51, "Alex"),
    54: (52, 14), 56: (54, 18), 58: (56, 8),
}


def matched_attacks(original, tag):
    """Require one destination per command, matching hit height and
    comparable startup. Drop conflicting paths to the same guest animation.
    """
    old_start, old_read = original
    new_start, new_read = tag
    found = {}
    high = {0x412, 0x512}
    buttons = (1, 2, 4, 8, 3, 12)
    openers = [direction | b for direction in (0x200, 0x400, 0x100, 0x40, 0x80, 0x20)
               for b in buttons]

    def follows(edges, read):
        return any(0 < read(i)[0] < 0x4000 and read(i)[2]
                   for i in edges.get(0x10, ()))

    def walk(old_edges, new_edges, depth):
        # Up to three inputs plus the final automatic follow-through.
        commands = openers if depth == 0 else (*buttons, 0x10) if depth < 3 else (0x10,)
        for cmd in commands:
            old, new = old_edges.get(cmd, ()), new_edges.get(cmd, ())
            if len(old) != 1 or len(new) != 1:
                continue
            power, height, first, a = old_read(next(iter(old)))
            native, level, start, b, name = new_read(next(iter(new)))
            if not (0 < power < 0x4000 and 0 < native < 0x4000 and first and start):
                continue
            if height != level and not (height in high and level in high):
                continue
            if abs(first - start) > 4:
                continue
            # Avoid mapping a single strike onto the first of two, or vice versa.
            if len(a.get(0x10, ())) > 1 or len(b.get(0x10, ())) > 1:
                continue
            if follows(a, old_read) != follows(b, new_read):
                continue
            found.setdefault((name, native), set()).add(power)
            if depth < 3:
                walk(a, b, depth + 1)

    walk(old_read(old_start)[3], new_read(new_start)[3], 0)
    for (name, native), values in sorted(found.items()):
        if len(values) == 1:
            yield json.dumps(name), native, next(iter(values))


def fighter_attacks(root, game, blocks, exe):
    path = game / "data006.bin"
    if not path.is_file():
        print("No data006.bin. Using the three replay-verified jab mappings only.")
        for fighter, key, cmd, name in ((7, 7, 0x201, "Fu_lp00"), (7, 7, 0x401, "Fu_lp00F"),
                                        (42, "Jun", 0x201, "Ju_lp00")):
            pack = guest_pack(root, key) if isinstance(key, str) else None
            if fighter == 42 and not pack:
                continue
            stance, read = expanded_graph(blocks, exe, key, pack)
            targets = read(stance)[3].get(cmd, ())
            if len(targets) == 1:
                yield fighter, json.dumps(name), 7, read(next(iter(targets)))[0]
        return
    if path.stat().st_size != 77284880:
        raise ValueError("Unexpected TTT2 data006.bin size")
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != TAG_MOVES_SHA256:
        raise ValueError("Unexpected TTT2 data006.bin checksum")
    starts = [m.start() - 4 for m in re.finditer(b"COM\0\0\0\0\0", data)]
    for fighter, (index, key) in FIGHTERS.items():
        pack = guest_pack(root, key) if isinstance(key, str) else None
        if isinstance(key, str) and not pack:
            continue
        original = expanded_graph(blocks, exe, key, pack)
        for row in matched_attacks(original, tag_graph(data, starts[index])):
            yield fighter, *row


def soldier_clips(game):
    """Resolve individual Combot strikes, never the conditional Cb_* dispatchers.
    Use the resident neutral-return variants with the closest attack windows.
    """
    path = game / "data006.bin"
    if not path.is_file():
        return
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != TAG_MOVES_SHA256:
        raise ValueError("Unexpected TTT2 move bank")
    base = data.index(b"[Combot]\0") - 0x20C
    idle, read = tag_graph(data, base)
    moves, count = struct.unpack_from(">II", data, base + 416)
    if idle != 1438 or count != 3577 or read(idle)[4] != "Cb_sKAM00_":
        raise ValueError("Unexpected TU3 Combot table")
    # Action, direct record, active window and unscaled power. Distinguish
    # the standing launch from the running right kick. The alternate i18
    # mid pulled the defender toward the soldier in Darkness. Treat 3807
    # as a continuation of the running kick, never as a new command.
    for action, index, first, end, power in (
            (295, 1503, 10, 10, 7), (296, 1722, 15, 15, 16), (300, 1857, 17, 17, 25),
            (301, 2058, 16, 16, 14), (305, 2037, 9, 9, 25), (353, 1545, 14, 14, 13),
            (354, 1724, 14, 14, 20), (355, 1912, 17, 17, 13), (356, 2097, 15, 15, 11),
            (364, 2116, 23, 25, 21), (372, 1544, 13, 13, 12),
            (373, 1647, 14, 15, 20), (375, 2004, 16, 16, 28), (376, 2179, 11, 12, 16),
            (3805, 2184, 15, 16, 16), (3808, 1923, 18, 18, 10), (3811, 2396, 19, 23, 20),
            (3812, 2375, 29, 30, 25)):
        native, level, start, links, name = read(index)
        row = base + 0x20C + moves + 112 * index
        neutral, hit = struct.unpack_from(">H6xI", data, row + 48)
        last = struct.unpack_from(">I", data, row + 104)[0]
        if ((native, start, last) != (power, first, end) or neutral != 0x8001 or
                0x10 in links):
            raise ValueError(f"Unsafe Combot variant for Crow {action}")
        yield action, index, json.dumps(name), hit, native, level, start, last


def soldier_labels(exe):
    """The four consecutive HUD name records in the supported US executable."""
    labels = []
    for rank in range(4):
        start = 0x12B98 + 20*rank
        name = exe[start:start+8].partition(b"\0")[0]
        if len(exe) < start+8 or exe[start-8] != 22+rank or not re.fullmatch(b"[A-Z]{3,7}", name):
            raise ValueError("Unexpected Force soldier label record")
        labels.append(name.decode("ascii"))
    return labels


def generate(root, overlay, scripts, exe, blocks, game):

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
    out.append("struct Attack { int action, power, first, last, recovery, neutral; };")
    array("Attack crowAttacks[]", (native_attack(blocks, 20, move) for move in
                                  (295, 296, 300, 301, 305, 353, 354, 355, 356, 364,
                                   372, 373, 375, 376, 3805, 3807, 3808, 3809, 3811, 3812)))
    array("Attack doctorAttacks[]", (native_attack(blocks, 18, move) for move in (336, 3650, 3659)))
    out.append("struct SoldierClip { int action; unsigned index; const char* name;"
               " unsigned hit, power, level, first, last; };")
    clips = list(soldier_clips(game))
    array("SoldierClip soldierClips[]", clips or [(0, 0, '""', 0, 0, 0, 0, 0)])
    out.append("struct FighterAttack { unsigned fighter; const char* name; int native, power; };")
    attacks = list(fighter_attacks(root, game, blocks, exe))
    array("FighterAttack fighterAttacks[]", attacks)
    print("Matched", len(attacks), "attack powers for", len({row[0] for row in attacks}), "fighters")
    out.append("// Boss time targets for carry-over. The run clock is separate.")
    ints("stageSeconds", (n // 60 for n in read(0x800B06F4, "5I")))
    ints("stageBonus", read(0x800B0708, "5I"))
    stages = [" ".join(label(ptr) for ptr in read(0x800B6558 + i * 8, "II")).strip()
              for i in range(5)]
    out.append("inline constexpr const char* stageNames[] = " + braces(map(json.dumps, stages)) + ";")
    out.append("inline constexpr const char* soldierNames[] = " + braces(map(json.dumps, soldier_labels(exe))) + ";")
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
        "struct CpuPace { unsigned index, base, delay[4], partnerDelay, partnerHold, offTarget, chainLimit, chainRoll[2]; };",
        "inline constexpr CpuPace cpuRows[3][5] = {",
    ]
    for level in range(3):
        out.append("    {")
        for index in indices:
            # 80061488 copies a 110-byte row to AI state +568. 80058958
            # takes the signed halfword at +572 and one of +574..580.
            row = 0x800231AC + (level * 10 + index) * 110
            base, *delay = cpu(row + 4, "5h")
            # 80061768 takes the larger of +618 and +622. The adjacent
            # continuation thresholds are read at 8005DB84 and 8005DDB0.
            a, roll_a, b, roll_b = cpu(row + 50, "4h")
            # 8006178C caps only the independent partner table at row 3.
            locks = cpu(0x80022FA4 + 30 * level + min(index, 3) * 6, "3h")
            if (min([base, *delay, *locks, roll_a, roll_b]) < 0 or min(a, b) < 1 or
                    max(locks[2], roll_a, roll_b) > 4096):
                raise ValueError("Invalid Force CPU row")
            out.append("        " + braces([index, base, braces(delay), *locks, max(a, b),
                                           braces([roll_a, roll_b])]) + ",")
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
    parser.add_argument("--tag-game", type=Path, default=DEFAULT_GAME, help="TTT2 Game directory with data006.bin")
    parser.add_argument("--check", action="store_true", help="verify all generated headers without writing")
    args = parser.parse_args()
    try:
        exe = (args.root / "disc/SLUS_004.02").read_bytes()
        if hashlib.sha256(exe).hexdigest() != EXE_SHA256:
            raise ValueError("Expected the SLUS-00402 executable listed in tools/bns_tool.py")
        overlay, scripts, blocks = read_tables(args.root, exe)
        for path, data in ((HEADER, generate(args.root, overlay, scripts, exe, blocks, args.tag_game)),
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
