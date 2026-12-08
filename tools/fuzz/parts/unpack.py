# UNPACK (sys/unpack.c: the far entry _unpack_chunks_far on crafted
# packed buffers, and each near routine (_upk_check_header, _upk_move_to_top, _upk_type_nop,
# _upk_type4_rle, _upk_type12_bitmask) with UNPACK's DGROUP words set as the entry sets them. Run in
# fuzz_targets.py's namespace (T, base_regs, _near_args, SCRATCH, STACK, DGROUP, struct ...). Written
# against the translation first (0 differ), then run against the C.
#
# The buffer is the scratch segment (the packed bytes from SCRATCH:0 or a random paragraph-aligned
# offset in it), its capacity below the segment's end. Everything is compared: every register, the
# flags, the scratch segment, DGROUP (UNPACK's _upk_* words and _upk_tail_buf are the assembly's own
# DGROUP bytes, a fuzzhost region), and the stack below SP (the saved words, the return addresses of
# the HUGEPTR calls, the six words the bitmask handler keeps there across its loop).
#
# A pass: a 12-byte big-endian header (size, a long folded into the check, type, check), then the
# type's data. The generator builds valid passes (type 4 RLE, type 12 bitmask, chained: a pass's output
# is the next pass's whole buffer), then mutates some: a byte of the header or the data, the packed
# length, the capacity; an empty-handler type is only used as a last pass (a non-last one loops on the
# same header for ever, in DOS too). Types whose handler index runs past _upk_handlers into
# _upk_type_ok (19-30 with a nonnegative entry) call into the middle of the entry: not generated.

_UPK_CS = 0x0C28
_UPK_V = dict(ptr_a_off=0x4DF6, ptr_a_seg=0x4DF8, ptr_b_off=0x4DFA, ptr_b_seg=0x4DFC,
              ptr_c_off=0x4DFE, ptr_c_seg=0x4E00, srcend_off=0x4E02, srcend_seg=0x4E04,
              src_off=0x4E06, src_seg=0x4E08, limit_off=0x4E0A, limit_seg=0x4E0C,
              buf_off=0x4E0E, buf_seg=0x4E10, n_lo=0x4E12, n_hi=0x4E14, tmp_lo=0x4E16, tmp_hi=0x4E18,
              wrap_lo=0x4E1A, wrap_hi=0x4E1C, aux_lo=0x4E1E, aux_hi=0x4E20, key=0x4E22,
              size_lo=0x4E24, size_hi=0x4E26, inlen_lo=0x4E28, inlen_hi=0x4E2A,
              stop_off=0x4E2D, stop_seg=0x4E2F, type=0x4E31, outlen_lo=0x4E33, outlen_hi=0x4E35)
_UPK_TAIL = 0x4E97
_UPK_STATE = (0x4DF6, 0x4E37)        # the words, up to _upk_handlers
_UPK_NOP_TYPES = (2, 3, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16)    # the empty handler, a nonnegative _upk_type_ok


def _upk_header(size, aux, typ):
    w = [size >> 16 & 0xFFFF, size & 0xFFFF, aux & 0xFFFF, aux >> 16 & 0xFFFF, typ]
    chk = 0
    for x in w:
        chk ^= x
    return struct.pack('>6H', w[0], w[1], w[2], w[3], typ, chk)


def _upk_data(rng, n):
    """bytes to pack: runs, repeats of one byte, random"""
    out = bytearray()
    while len(out) < n:
        m = rng.choice((1, 2, 3, rng.randrange(1, 40), rng.randrange(1, 600)))
        if rng.random() < 0.5:
            out += bytes([rng.choice((0, 0xFF, rng.getrandbits(8)))]) * m
        else:
            out += bytes(rng.getrandbits(8) for _ in range(m))
    return bytes(out[:n])


def _upk_rle(rng, data, last, lits=None):
    """lits, if given, gets the offsets (in the pass) of the plain literal bytes"""
    key = rng.choice((0x90, 0, 0xFF, rng.getrandbits(8)))
    if data.count(key) > len(data) // 16:
        # a frequent key (each one written twice) can make the packed data longer than the output by
        # more than 400h bytes, and the data moved to end at the buffer + the size then starts below
        # the buffer: a rarer key, as a packer would choose
        key = min(range(256), key=lambda v: (data.count(v), v))
    out = bytearray()
    i = 0
    while i < len(data):
        b = data[i]
        j = i
        while j < len(data) and data[j] == b and j - i < 256:
            j += 1
        run = j - i
        if run >= 4 and b != key:           # (key, key is the key itself: a run of it is written as pairs)
            out += bytes([key, b, run & 0xFF])          # a count of 256 is written 0
            i = j
        elif b == key:
            out += bytes([key, key])
            i += 1
        else:
            if lits is not None:
                lits.append(13 + len(out))
            out.append(b)
            i += 1
    typ = 4 | (0x8000 if last else 0)
    return _upk_header(len(data), rng.getrandbits(32), typ) + bytes([key]) + bytes(out)


def _upk_bitmask(rng, data, last):
    fill = rng.choice((0, 0xFF, rng.getrandbits(8)))
    n = len(data)
    nbits = (n + 31) // 32 * 32
    bits = [1 if b == fill and rng.random() < 0.95 else 0 for b in data]
    if all(bits):
        # at least one literal: the bit loop stops only on a literal that reaches the end of the
        # literals; a pass with none reads on past them (in DOS, through memory)
        bits[rng.randrange(n)] = 0
    lits = bytes(b for b, f in zip(data, bits) if not f)
    # the fill bytes after the last literal come from the pad loop: their bits are anything
    bits += [rng.getrandbits(1) for _ in range(nbits - n)]
    mask = bytearray()
    for k in range(0, nbits, 32):
        v = 0
        for b in bits[k:k + 32]:
            v = v << 1 | b
        mask += struct.pack('>I', v)
    typ = 12 | (0x8000 if last else 0)
    return _upk_header(n, rng.getrandbits(32), typ) + struct.pack('>H', fill | rng.getrandbits(8) << 8) + bytes(mask) + lits


def _upk_packed(rng, mutate=False):
    """a packed buffer: one to three passes, the last marked. mutate: one pass, changed only where
    the original stays in its buffer (a random change elsewhere, in a mask, a key, a run's count or a
    header, makes it read or write on through memory, which the fuzz cannot compare)"""
    n = rng.choice((1, 2, 31, 32, 33, 0x3FF, 0x400, 0x401, rng.randrange(1, 0x300), rng.randrange(0x300, 0x2400)))
    data = _upk_data(rng, n)
    if mutate:
        kind = rng.choice(('check', 'rle', 'rle', 'rle_size', 'bm', 'bm'))
        if kind in ('check', 'rle', 'rle_size'):
            lits = []
            d = bytearray(_upk_rle(rng, data, True, lits))
            key = d[12]
            if kind == 'check':
                d[10 + rng.randrange(2)] ^= 1 << rng.randrange(8)
            elif kind == 'rle':
                for _ in range(rng.randrange(1, 4)):
                    if lits:
                        d[rng.choice(lits)] = rng.choice([v for v in range(256) if v != key][:255])
            else:
                # not so small that the packed data, moved to end at the buffer + the size (all but its
                # last 400h bytes), starts below the buffer
                low = max(1, len(d) - 13 - 0x400)
                size = max(low, n + rng.choice((-1, 1, rng.randrange(-n, 0x100))))
                d[:12] = _upk_header(size, rng.getrandbits(32), 0x8004)
            return d
        d = bytearray(_upk_bitmask(rng, data, True))
        nmask = (n + 31) // 32 * 4
        for _ in range(rng.randrange(1, 4)):
            i = rng.choice((13, 14 + nmask + rng.randrange(len(d) - 14 - nmask) if len(d) > 14 + nmask else 13))
            d[i] = rng.getrandbits(8)
        return d
    kinds = [rng.choice(('rle', 'bm', 'nop')) for _ in range(rng.choice((1, 1, 2, 3)))]
    if 'nop' in kinds[1:]:
        kinds = [k for k in kinds if k != 'nop'] or ['nop']
    for i, kind in enumerate(kinds):
        last = i == 0
        if kind == 'rle':
            data = _upk_rle(rng, data, last)
        elif kind == 'bm':
            data = _upk_bitmask(rng, data, last)
        else:
            data = _upk_header(len(data), rng.getrandbits(32), rng.choice(_UPK_NOP_TYPES) | 0x8000) + data
    return bytearray(data)


def _upk_offset(rng):
    """the buffer's offset in the scratch segment: not one whose key byte (+0Ch) is the last of a
    paragraph, (offset + 12) mod 16 = 15: _upk_type4_rle's `inc _upk_src_off` then leaves _upk_src
    unnormalised (xxxx:0010h), its copy loop's normalised pointer never equals it, and the copy runs
    down through memory (an original bug, kept in sys/unpack.c; the game's buffers start a paragraph)"""
    while True:
        off = rng.choice((0, 0, 0x10 * rng.randrange(0, 0x100), rng.randrange(0, 0x40)))
        if (off + 12) & 15 != 15:
            return off


def _upk_mutate(rng, d):
    """a few random bytes changed, most in the header (_upk_check_header's target only)"""
    for _ in range(rng.randrange(1, 4)):
        i = rng.randrange(len(d)) if rng.random() < 0.3 else rng.randrange(min(len(d), 12))
        d[i] = rng.getrandbits(8)
    return d


def g_unpack_far(rng, k):
    r = base_regs(rng)
    d = _upk_packed(rng, mutate=k % 4 == 3)
    off = _upk_offset(rng)
    cap = 0x10000 - off - 0x10
    if rng.random() < 0.2:
        # at least 400h: the bitmask handler's last 400h bytes go to the limit - 400h
        cap = rng.randrange(max(len(d), 0x400), cap + 1)
    inlen = len(d)
    r['ds'] = DGROUP
    r['edi'] = SCRATCH; r['esi'] = off
    r['ebx'] = 0; r['eax'] = inlen
    r['edx'] = 0; r['ecx'] = cap
    fill = bytes(rng.getrandbits(8) for _ in range(0x100))
    return r, [(SCRATCH * 16, fill * 0x100), (SCRATCH * 16 + off, bytes(d))]


def _upk_dg(name, v):
    return (DGROUP * 16 + _UPK_V[name], struct.pack('<H', v & 0xFFFF))


def _upk_state(rng, d, off, cap, inlen):
    """UNPACK's words as the entry leaves them before a handler: the buffer, the limit, the packed
    length, and what _upk_check_header read (size, outlen, aux, type); the others random"""
    hdr = struct.unpack('>6H', bytes(d[:12]))
    size = hdr[0] << 16 | hdr[1]
    mem = [(DGROUP * 16 + _UPK_STATE[0], bytes(rng.getrandbits(8) for _ in range(_UPK_STATE[1] - _UPK_STATE[0])))]
    mem += [(DGROUP * 16 + _UPK_TAIL, bytes(rng.getrandbits(8) for _ in range(0x405)))]
    lim = SCRATCH * 16 + off + cap
    for name, v in (('buf_off', off), ('buf_seg', SCRATCH), ('limit_off', lim & 0xF), ('limit_seg', lim >> 4),
                    ('inlen_lo', inlen), ('inlen_hi', inlen >> 16), ('size_lo', size), ('size_hi', size >> 16),
                    ('outlen_lo', size), ('outlen_hi', size >> 16), ('aux_lo', hdr[2]), ('aux_hi', hdr[3]),
                    ('type', hdr[4])):
        mem.append(_upk_dg(name, v))
    return mem


def _upk_handler_case(rng, kind):
    r = base_regs(rng)
    if rng.random() < 0.25:
        while True:                     # a pass changed where the original stays bounded, of this type
            d = _upk_packed(rng, mutate=True)
            if (d[9] == 4) == (kind == 'rle'):
                break
    else:
        data = _upk_data(rng, rng.choice((1, 33, 0x400, rng.randrange(1, 0x300), rng.randrange(0x300, 0x2400))))
        d = bytearray(_upk_rle(rng, data, True) if kind == 'rle' else _upk_bitmask(rng, data, True))
    off = _upk_offset(rng)
    cap = 0x10000 - off - 0x10
    if rng.random() < 0.2:
        # at least 400h: the bitmask handler's last 400h bytes go to the limit - 400h
        cap = rng.randrange(max(len(d), 0x400), cap + 1)
    inlen = len(d)
    r['ds'] = DGROUP
    r['esp'] = 0xFE00
    fill = bytes(rng.getrandbits(8) for _ in range(0x100))
    return r, [(SCRATCH * 16, fill * 0x100), (SCRATCH * 16 + off, bytes(d))] + _upk_state(rng, d, off, cap, inlen)


def g_unpack_rle(rng, k): return _upk_handler_case(rng, 'rle')
def g_unpack_bitmask(rng, k): return _upk_handler_case(rng, 'bm')


def g_unpack_check(rng, k):
    """a header at the buffer: valid, or with a word changed; any type"""
    r = base_regs(rng)
    size = rng.choice((0, 1, 0xFFFFF, 0x100000, 0xFFFFFFFF, rng.randrange(0, 0x100000), rng.getrandbits(32)))
    typ = rng.choice((rng.getrandbits(16), rng.randrange(0, 0x40), rng.randrange(0, 0x40) | 0x8000,
                      0x1E, 0x801E, 0x1F))
    d = bytearray(_upk_header(size, rng.getrandbits(32), typ))
    if k & 1:
        d = _upk_mutate(rng, d)
    off = rng.choice((0, rng.randrange(0, 0xFFF0)))
    r['ds'] = DGROUP
    mem = [(DGROUP * 16 + _UPK_STATE[0], bytes(rng.getrandbits(8) for _ in range(_UPK_STATE[1] - _UPK_STATE[0]))),
           (DGROUP * 16 + _UPK_TAIL, bytes(rng.getrandbits(8) for _ in range(4))),
           (SCRATCH * 16 + off, bytes(d)), _upk_dg('buf_off', off), _upk_dg('buf_seg', SCRATCH)]
    return r, mem


def g_unpack_move(rng, k):
    """the size, the limit and the buffer: data copied up, or no room"""
    r = base_regs(rng)
    r['ds'] = DGROUP
    off = rng.randrange(0, 0x1000)
    # not 0: n = 0 makes the count borrow to FFFFh:000Eh, and the copy runs on downwards through
    # the whole megabyte (in DOS, over the program; kept as the original in sys/unpack.c, a quirk of
    # the count stepped like a pointer)
    size = rng.choice((1, 2, 15, 16, 17, rng.randrange(1, 0x8000), rng.randrange(1, 0xF000)))
    # the limit at least the size (rounded up), so the source, limit - size, stays in the scratch
    # segment: a limit below it copies from below the segment (in DOS, into whatever is there)
    low = max(off, (size + 15) & ~15)
    lim = rng.choice((0xFFF0, rng.randrange(low, 0xFFF1), min(0xFFF0, off + ((size + 15) & ~15) + rng.randrange(0, 0x40))))
    seg = bytes(rng.getrandbits(8) for _ in range(0x100)) * 0x100
    if k % 4 == 3:
        # 64 KB or more: the count's high word is not 0, and the copy comes out short (16 bytes for
        # each 64 KB, kept as the original), so the limit can lie in the next segment (the stack
        # segment's first bytes, far below SP) and the writes stay there
        off = rng.randrange(0, 0x100)          # Odd too (a word read across F0000h; the fuzz host's two segments are one block)
        size = 0x10000 + rng.choice((1, 16, 17, rng.randrange(1, 0x400)))
        n = (size + 15) & ~15
        lim = SCRATCH * 16 + off + n + rng.choice((0, 0x10, rng.randrange(0, 0x400)))
        mem = [(SCRATCH * 16, seg), (STACK * 16, seg[:0x800]),
               (DGROUP * 16 + _UPK_STATE[0], bytes(rng.getrandbits(8) for _ in range(_UPK_STATE[1] - _UPK_STATE[0]))),
               _upk_dg('buf_off', off), _upk_dg('buf_seg', SCRATCH), _upk_dg('limit_off', lim & 15),
               _upk_dg('limit_seg', lim >> 4), _upk_dg('size_lo', size), _upk_dg('size_hi', size >> 16)]
        return r, mem
    mem = [(SCRATCH * 16, seg),
           (DGROUP * 16 + _UPK_STATE[0], bytes(rng.getrandbits(8) for _ in range(_UPK_STATE[1] - _UPK_STATE[0]))),
           _upk_dg('buf_off', off), _upk_dg('buf_seg', SCRATCH), _upk_dg('limit_off', lim),
           _upk_dg('limit_seg', SCRATCH), _upk_dg('size_lo', size), _upk_dg('size_hi', size >> 16)]
    return r, mem


def g_unpack_nop(rng, k):
    r = base_regs(rng)
    return r, []


_UPK_ALL = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')

TARGETS += [
    T('unpack_far', _UPK_CS, 0x0000, 'far', g_unpack_far, regs=_UPK_ALL, stack=True,
      what='crafted packed buffers (RLE, bitmask, empty passes, chained, some mutated): registers, flags, '
           'the buffer, UNPACK\'s DGROUP words, the stack'),
    T('unpack_check_header', _UPK_CS, 0x0A09, 'near', g_unpack_check, regs=_UPK_ALL, stack=True,
      what='headers valid and changed, every type: the carry, the words read and put back'),
    T('unpack_move_to_top', _UPK_CS, 0x007E, 'near', g_unpack_move, regs=_UPK_ALL, stack=True,
      what='sizes and limits: the copy up (short for 64 KB or more), or no room'),
    T('unpack_type_nop', _UPK_CS, 0x0193, 'near', g_unpack_nop, regs=_UPK_ALL, stack=True,
      what='the empty handler'),
    T('unpack_type4_rle', _UPK_CS, 0x0194, 'near', g_unpack_rle, regs=_UPK_ALL, stack=True,
      what='an RLE pass with the entry\'s state, valid and mutated'),
    T('unpack_type12_bitmask', _UPK_CS, 0x04B0, 'near', g_unpack_bitmask, regs=_UPK_ALL, stack=True,
      what='a bitmask pass with the entry\'s state, valid and mutated'),
]
