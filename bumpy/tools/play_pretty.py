"""Start BUMPY in world PRETTY, level 1, in a js-dos session, every input read back from memory.


    python3 tools/play_pretty.py [--exe EXE] [--out DIR] [--fifo PATH]

    from play_pretty import pretty
    with Session(...) as s: pretty(s, log)          # returns when the ball rests in cell 40

The password is written into the "AAAAAA" string (DS:25A6) with a p: step (86 s to the level instead
of 166 s); with poke=False each letter is stepped with
ArrowDown/ArrowUp until its byte is right, and each ArrowRight is checked (one Down after it must change
the next letter, not this one). The question is checked on screen (protect_state = 1), the answer read from copy_protect's own frame
(the stack copy of tab2, want 50 bytes after it) and written into val (52 after it), and world_id
(DS:79B2) must be 5 at the end. Before that: the question is drawn from the seed title_wait_seed (DS:119C):
poked to 0x1234 it asks for 7 (k = 4). The answer is a stack byte,
found at DS:B1DE, and when that does not count up with Right it is found again by comparing dumps.
Space is held, not tapped (a tap was lost once). Then the PRETTY map: Space until bfb0 (DS:856E) is 40.
With --fifo PATH the session then serves steps from a named pipe, as rungame_session.py --fifo does.
Needs the game data (BUMPY_DATA, default ~/game/data) and Exhume (EXHUME, default ../exhume).
"""
import os, sys, time
EXHUME = (os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'))
sys.path.insert(0, os.path.join(EXHUME, 'tools'))
from rungame_session import Session as _Session
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def in_build(path, what):
    """A session's dumps and traces hold game state and belong under build/ (never committed). A path
    is taken from the current directory as the user wrote it; anywhere outside ROOT/build is refused (an earlier pass:
    a driver that chdir'd wrote dump directories at the repository root)."""
    full = os.path.realpath(os.path.expanduser(path))
    if not (full + os.sep).startswith(os.path.join(os.path.realpath(ROOT), 'build') + os.sep):
        raise SystemExit('%s %s is outside %s/build: game state stays under build/' % (what, path, ROOT))
    return path


SWEEP = os.path.join(ROOT, 'build', 'allcontrols', 'sweep.pid')     # a run of all the play tests leaves its pid here
PLAYING = os.path.join(ROOT, 'build', 'playing')                    # one file per live session: its pid


def alive(pid):
    try: os.kill(int(pid), 0); return True
    except (OSError, ValueError): return False


def sweep_running():
    """The pid of a live run of all the play tests, or None. Two play experiments beside
    it cost three of them their copy-protection question (the emulators share the processor)."""
    try: pid = open(SWEEP).read().strip()
    except OSError: return None
    return pid if alive(pid) else None


def sessions():
    """The live play sessions, [(pid, output prefix)], from the marks in build/playing/ (a dead
    session's mark is removed)"""
    out = []
    for f in sorted(os.listdir(PLAYING)) if os.path.isdir(PLAYING) else []:
        if alive(f): out.append((int(f), open(os.path.join(PLAYING, f)).read().strip()))
        else:
            try: os.remove(os.path.join(PLAYING, f))
            except OSError: pass
    return out


def descendants(pid):
    kids = {}
    for d in os.listdir('/proc'):
        if d.isdigit():
            try: kids.setdefault(int(open('/proc/%s/stat' % d).read().rsplit(')', 1)[1].split()[1]), []).append(int(d))
            except (OSError, IndexError, ValueError): pass
    out, todo = [], [pid]
    while todo:
        for k in kids.get(todo.pop(), []): out.append(k); todo.append(k)
    return out


def stop(pid, wait=5.0):
    """Ends the play session whose driver is PID, and the emulator under it. Only a pid with a mark
    in build/playing/ is taken (a mark is written by Session alone, with the driver's own pid), never the
    caller or one of its ancestors: nothing is matched by name (`pkill -f` with a pattern
    that was on my own command line killed my shell). Returns the session's output prefix."""
    import signal
    pid = int(pid); live = dict(sessions())
    if pid not in live: raise SystemExit('pid %d is not a play session (no mark in %s)' % (pid, PLAYING))
    p = os.getpid(); mine = [p]
    while p > 1:
        try: p = int(open('/proc/%d/stat' % p).read().rsplit(')', 1)[1].split()[1]); mine.append(p)
        except (OSError, IndexError, ValueError): break
    if pid in mine: raise SystemExit('pid %d is this process or one of its ancestors: not stopped' % pid)
    under = descendants(pid)
    for sig in (signal.SIGTERM, signal.SIGKILL):
        for q in [pid] + under:
            try: os.kill(q, sig)
            except OSError: pass
        t = time.time()
        while time.time() - t < wait and any(alive(q) and not zombie(q) for q in [pid] + under): time.sleep(0.1)
        if not any(alive(q) and not zombie(q) for q in [pid] + under): break
    try: os.remove(os.path.join(PLAYING, str(pid)))
    except OSError: pass
    return live[pid]


def zombie(pid):
    try: return open('/proc/%d/stat' % pid).read().rsplit(')', 1)[1].split()[0] == 'Z'
    except (OSError, IndexError): return True


class Session(_Session):
    """rungame_session.Session with the output prefix checked (in_build); drivers import it from here.
    Refused while a control sweep runs, unless the sweep itself started it (BUMPY_SWEEP is the
    sweep's pid); and each live session leaves its pid in build/playing/, which the sweep reads before it
    starts."""
    def __init__(self, data, exe, prefix, **kw):
        in_build(prefix, 'the session output')
        pid = sweep_running()
        if pid and os.environ.get('BUMPY_SWEEP') != pid:
            raise SystemExit('a control sweep is running (pid %s, %s): no play session beside it' % (pid, SWEEP))
        os.makedirs(PLAYING, exist_ok=True); self._mark = os.path.join(PLAYING, str(os.getpid()))
        open(self._mark, 'w').write(prefix + '\n')
        try: _Session.__init__(self, data, exe, prefix, **kw)
        except BaseException: self._unmark(); raise

    def _unmark(self):
        try: os.remove(self._mark)
        except OSError: pass

    def close(self):
        try: _Session.close(self)
        finally: self._unmark()
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frames
import names as N      # Symbol names, carried by make rename ([rename] also)

M = '@Turbo C++ - Copyright 1990+'          # C0's string is at DS:4
def ds(x): return M + '%X' % (x - 4)
FL1, BFB0, LETTERS, SEED, ANSWER = 0x792C, 0x856E, 0x25A6, 0x119C, 0xB1DE
QFLAG, WORLD = 0x119A, 0x79B2                # 1 while a question is up; world_id (PRETTY: 5)
TAB2 = bytes([0, 0, 4, 6, 7, 5, 15, 16, 24, 19, 28, 26, 25, 27, 17, 18])   # copy_protect's answers
PASSWORD = 'PRETTY'
# Any world's password; world_id is its index + 2 (world 1 has none), D<world_id>.BUM its levels
WORLDS = ['ACCESS', 'BUTTON', 'ISLAND', 'PRETTY', 'WINNER', 'ZOMBIE', 'LOVELY', 'SYSTEM']


def byte(s, addr): return s.dump('m', ds(addr), 1)[0]


def start_cell(world):
    """level 1's start cell of WORLD (the record counts from 1), from tools/bumdec.py"""
    import bumdec
    d = os.path.expanduser(os.environ.get('BUMPY_DATA', '~/game/data'))
    return bumdec.levels(bumdec.unpack(open(os.path.join(d, 'D%d.BUM' % world), 'rb').read()))[0]['start'] - 1


class NotOffered(Exception):
    """The video menu has no line for the key asked for. Not a RuntimeError: started() does not try
    again (`--video F1` cost three sessions and four minutes before it failed)."""


def menu_keys(s):
    """The keys the video menu offers, {'F2': 'EGA', 'F3': 'VGA'}: the lines of menu_mode_strs whose
    mode_avail byte is 1, read from the game's memory as _video_menu_far reads them (the emulator's text
    screen is not in the memory a d: step reads: B800:0 dumps as zeros); {} when they do not read as lines"""
    import re
    at = {}
    for l in open(os.path.join(ROOT, 'symbols.tsv')):
        f = l.split('\t')
        if len(f) > 1 and f[0][1:] in (N.MODE_AVAIL, N.MENU_STRS) and f[1].startswith('DS:'): at[f[0][1:]] = int(f[1][3:], 16)
    if len(at) != 2: return {}
    avail = s.dump('av', ds(at[N.MODE_AVAIL]), 6); lines = s.dump('ml', ds(at[N.MENU_STRS]), 90).decode('latin1')
    out = {}
    for i in range(6):
        m = re.match(r'< (F\d) >: (\w+) *\$', lines[15 * i:15 * i + 15])
        if not m: return {}
        if avail[i] == 1: out[m.group(1)] = m.group(2)
    return out


def pretty(s, log=print, poke=True, password=PASSWORD, video='F3'):
    """into level 1 of PASSWORD's world (PRETTY by default); returns (fl1, cell) at the start"""
    PASSWORD = password; world = WORLDS.index(password) + 2; home = start_cell(world)
    # VIDEO is the first menu's key. Under the emulator the menu offers F2 (EGA) and F3 (VGA, every
    # control) only; the strings for F1 CGA, F4 Tandy, F5 MCGA and F6 VGA256 exist but those keys do nothing
    # here (the menu stays up and the start fails at the copy-protection question).
    # The menu is GFXMODE's _video_menu_far: it prints the lines whose _mode_avail byte is 1 (a fixed
    # table in the EXE: 0,1,1,0,0,0; nothing writes it, no hardware is asked) and waits for F2 or F3 only.
    s.steps('w:10000')
    offered = menu_keys(s)
    if offered and video not in offered:
        raise NotOffered('the video menu offers %s: no %s' % (', '.join('%s (%s)' % kv for kv in sorted(offered.items())), video))
    s.steps('k:' + video, 'w:5000', 'k:F5', 'w:15000', 'k:Space', 'w:10000')
    for _ in range(3): s.steps('k:ArrowDown', 'w:300')
    s.steps('k:Enter', 'w:3000')                                   # the password screen
    pa = LETTERS
    if s.dump('pw', ds(pa), 6) != b'AAAAAA':                       # not where it was found first
        big = s.dump('big', ds(4), 0xFFF0); pa = big.find(b'AAAAAA\0') + 4
    if poke:
        # Write the letters instead of stepping them (one tap per letter step, ~100 s)
        s.step('p:' + ds(pa) + ':' + PASSWORD.encode().hex().upper())
    for i, ch in enumerate(PASSWORD if not poke else ''):
        for _ in range(60):
            c = byte(s, pa + i)
            if c == ord(ch): break
            s.steps('k:ArrowDown' if c < ord(ch) else 'k:ArrowUp', 'w:250')
        if i == len(PASSWORD) - 1: break
        skip = False
        for _ in range(10):                                        # ArrowRight, checked
            if not skip: s.steps('k:ArrowRight', 'w:300')
            skip = False
            b0 = s.dump('b', ds(pa), 6); s.steps('k:ArrowDown', 'w:300'); b1 = s.dump('b', ds(pa), 6)
            if b1[i] != b0[i]: s.steps('k:ArrowUp', 'w:300'); continue      # the Right was lost
            if b1[i + 1] == b0[i + 1]: skip = True; continue                   # the Down was lost
            break
    got = s.dump('pw', ds(pa), 6)
    log('password', got)
    if got != PASSWORD.encode():
        # the last check's Down may have stepped the next letter: put each letter right again
        raise RuntimeError(f'password reads {got!r}')
    s.steps('k:Space', 'w:9000')
    for _ in range(3): s.steps('k:ArrowUp', 'w:300')
    s.step('p:' + ds(SEED) + ':3412')                              # title_wait_seed = 0x1234: the answer is 7
    s.steps('k:Enter', 'w:3000')
    # The question is up when protect_state is 1; copy_protect's frame holds tab2 (its answers), and
    # 50 bytes after it want, 52 after it val (found on the question screen: DS:B1AA, B1DC, B1DE)
    for t in range(40):
        if byte(s, QFLAG) == 1: break
        # The Enter was lost once (BUTTON): with no question after 10 s, Enter again
        if t in (20, 30): s.steps('k:Enter', 'w:3000'); log('no question yet: Enter again')
        s.steps('w:500')
    else: raise RuntimeError('no question on screen (protect_state is not 1)')
    s.step('s:question')
    big = s.dump('frame', ds(4), 0xFFF0)
    # tools/frames.py finds the frame by copy_protect's own initialised arrays, above _DATA
    t = frames.find(big, N.COPY_PROTECT).get('tab2')
    if t is None: raise RuntimeError('copy_protect\'s frame not found')
    want = byte(s, t + 50); va = t + 52
    if want not in TAB2[2:]: raise RuntimeError(f'want reads {want} at DS:{t + 50:X}')
    s.step('p:' + ds(va) + ':%02X' % want)
    v = byte(s, va)
    log('answer', v, 'want', want, 'at DS:%X' % va)
    if v != want: raise RuntimeError(f'the answer reads {v}, not {want}')
    for _ in range(5):                                             # Space held: a tap can be lost
        s.steps('h:Space:250', 'w:2000')
        if byte(s, QFLAG) != 1: break
    if byte(s, QFLAG) == 0xFF: raise RuntimeError('the answer was refused (ERROR)')
    for t in range(40):                                            # the PRETTY map, then level 1
        c = byte(s, BFB0)
        if c == home: break
        if t % 6 == 2: s.steps('h:Space:250')
        s.steps('w:1000')
    s.steps('w:2000')
    f, c = byte(s, FL1), byte(s, BFB0)
    log('in level: %s %02X cell %d' % (N.PATH, f, c))   # The label is the symbol's name (it follows a rename)
    w = byte(s, WORLD)
    log('world_id', w)  # a log label, not a lookup
    # Cell 40 alone is not proof: a failed question falls back to world 1, whose level 1 starts
    # in cell 40 too; world_id must be PRETTY's 5
    if c != home or w != world: raise RuntimeError(f'not in {PASSWORD} level 1 (cell {c}, world_id {w})')
    return f, c


class started:
    """`with started(exe, out, log) as s:` is a session already in level 1 of PASSWORD's world. The
    start is tried again, in a new session, when pretty() fails ("no question on screen" three times
    in one sweep; every loss so far was at the start, before any step of the driver): TRIES sessions in all,
    each failure logged. The failure of the last try is raised."""
    def __init__(self, exe, out, log=print, password=PASSWORD, tries=3, start=None, video=None):
        self.a = (exe, out, log, password, tries, start or pretty); self.s = None; self.tries = 0
        self.kw = {'video': video} if video else {}        # Another video mode than VGA (pretty's VIDEO)

    def __enter__(self):
        exe, out, log, password, tries, start = self.a
        for n in range(1, tries + 1):
            self.tries = n
            self.s = Session(os.environ.get('BUMPY_DATA', '~/game/data'), exe, out.rstrip('/') + '/', as_name='BUMPY.EXE')
            try: self.at = start(self.s, log, password=password, **self.kw); return self.s
            except RuntimeError as e:
                self.s.close(); self.s = None
                if n == tries: raise
                log('start %d of %d failed (%s): a new session' % (n, tries, e))
            except BaseException:                        # NotOffered, a signal: no retry, and no session left behind
                self.s.close(); self.s = None; raise

    def __exit__(self, *x):
        if self.s: self.s.close()


def code_phys(s, ip):
    """(physical address of _TEXT's IP, CS) in session S, from C0's string (DS:4; Exhume's Session.find)"""
    ds4 = s.find(M[1:-1])
    # Every break of the play tools is placed through here, so the session learns the stack area first
    # and its b: steps zero the stale IP:CS pairs of their address (Exhume's Session.set_stack): a hold seen
    # by is_held, wait_held, step_frame or step_loop is then one that happened with the break set
    s.set_stack(ds4 - 4 + frames.DGROUP_END, 0x10000 - frames.DGROUP_END)
    return ds4 - 4 - frames.DS0_IMAGE + ip, (ds4 - 4 - frames.DS0_IMAGE) >> 4


def stack_area(s):
    """the physical address and length of the stack (above dgroup_end, to DS:FFFF)"""
    ds4 = s.find(M[1:-1])
    return ds4 - 4 + frames.DGROUP_END, 0x10000 - frames.DGROUP_END


def is_held(s, ip, cs):
    """An earlier pass: Exhume's Session.is_held (the pushed IP and CS on the stack)"""
    return s.is_held(cs * 16 + ip, *stack_area(s))


def hold_read(s, func, log=print, tries=8, ms=100):
    """With a b: step already at FUNC's epilogue, wait until the game is held there; then FUNC's
    locals and globals by name (frames.watch on a dump of DS:4 onward), or None if it never got there"""
    ip = frames.exit_ip(func); phys, cs = code_phys(s, ip)
    for _ in range(tries):
        s.step('w:%d' % ms)
        if is_held(s, ip, cs):
            d = s.dump('held', ds(4), 0xFFF0)
            return frames.watch(d, func, stopped=True)
    return None


def in_loop(s, func=N.LOOP_A, ms=200):
    """Is the game in its main loop? Held a moment in FUNC (called once a frame by game_run's
    loop) with Exhume's b:/u: steps, the timer interrupt pushes FUNC's held IP and CS on the stack"""
    import struct
    ip = frames.exit_ip(func)
    r = [l for l in s.step('m:' + M[1:-1]) if l.startswith('memory ')]
    ds4 = int(r[0].split(': ')[1].split()[0], 16)
    phys = ds4 - 4 - frames.DS0_IMAGE + ip; cs = (ds4 - 4 - frames.DS0_IMAGE) >> 4
    s.step('b:%X' % phys); s.step('w:%d' % ms)
    d = s.dump('loop', ds(0xA200), 0x2000)
    s.step('u:%X' % phys)
    w = [struct.unpack('<H', d[i:i + 2])[0] for i in range(0, len(d) - 1, 2)]
    return any(w[i] == ip and w[i + 1] == cs for i in range(len(w) - 1))


def start_play(s, log=print, key='ArrowDown'):
    """The level waits in key_wait (cmd = 0 until a key) after pretty(); press KEY (Down: nothing on
    the start tiles of the levels used) and wait until the main loop runs, so every hold starts there"""
    for t in range(5):
        s.steps(f'h:{key}:100', 'w:100')
        if in_loop(s):
            log('in the main loop (held in mon_think) after %d key(s)' % (t + 1)); return True
    raise RuntimeError('the main loop did not start')


def serve(s, fifo):
    """serve session S's steps from the named pipe FIFO (rungame_session.py --fifo's protocol:
    shared by play_pretty and play_lift)"""
    fifo = os.path.abspath(fifo)
    if os.path.exists(fifo): os.remove(fifo)
    os.mkfifo(fifo)
    with open(fifo + '.out', 'w', buffering=1) as o:
        o.write('ready\n')
        try:
            while True:
                with open(fifo) as f:
                    for line in f:
                        line = line.strip()
                        if not line: continue
                        if line == 'q': o.write('> q\nbye\n'); return 0
                        o.write('> ' + line + '\n')
                        for st in (x.strip() for x in line.split(';')):
                            if st:
                                for l in s.step(st): o.write(l + '\n')
                        o.write('ok\n')
        finally:
            os.remove(fifo)


def hold_at_start(s, func=N.LOOP_A, log=print, key='ArrowDown'):
    """Hold the game in FUNC (called every frame) in its first frames after the level starts,
    before the ball's first bounce on PRETTY's crumbling start tiles: b: at FUNC's epilogue, then the key
    key_wait waits for; the game stays held (a fifo client's u: step, or a --watch --break poll, lets it go).
    The key itself is up again after 100 ms (an h: step). What stays is the game's own latch: cmd
    keeps the last key (input_poll writes it only while a key is down; key_wait leaves the start key in it)
    until the ball's first landing uses it, so cmd reads 02h (Down) for the first passes of every held
    session, as it does for a player who starts the level with Down. There is nothing to release; a driver
    that wants another first command presses its key before the first landing (pass 7 on PRETTY 1)."""
    ip = frames.exit_ip(func); phys, cs = code_phys(s, ip)
    s.step('b:%X' % phys)
    s.steps(f'h:{key}:100')
    for _ in range(20):
        if is_held(s, ip, cs):
            log(f'held in {func} at the level start (b:{phys:X}; u:{phys:X} lets it go)'); return phys
        s.step('w:100')
    s.step('u:%X' % phys)
    raise RuntimeError(f'not held in {func} after the key')


BSS = (0x791A, 0xA1B4)       # GAME's _BSS (the game state a trace records), from map/bss.tsv


def step_frames(s, phys, n, log=print, ms=20, other=None, keys=(), trace=None, mid=None):
    """From a hold at PHYS (hold_at_start), N times: let the game go for about a frame and hold it
    again (Exhume's Session.step_frame), then log the ball and tile-animation slot 0 when they change.
    Returns the lines logged: 'fl1 00 cell 40 tileu 08 slot0 00/47/00 next 00'"""
    import struct
    sym = {l.split('\t')[0][1:]: int(l.split('\t')[1][3:], 16)
           for l in open(os.path.join(frames.ROOT, 'symbols.tsv')) if '\tDS:' in l}
    st, ln = stack_area(s); out = []
    # OTHER (a function called later in the same loop pass: mon_check_catch after mon_think) makes
    # each step exactly one pass (Exhume's Session.step_loop); without it, about a frame (step_frame)
    ob = code_phys(s, frames.exit_ip(other))[0] if other else None
    keys = [(int(k.split(':', 1)[0]), k.split(':', 1)[1]) for k in keys]; ups = []
    for i in range(n):
        ks = [k for j, k in keys if j == i]
        for k in [k for k in ks if k.startswith('D:')]:   # Exact: D:Key:P, the key down while held,
            key, p = k[2:].rsplit(':', 1)                  # read on the next pass, up P passes later
            s.step('D:' + key); ups.append((i + int(p), key))
        for j, key in [u for u in ups if u[0] == i]: s.step('U:' + key); ups.remove((j, key))
        ks = [k for k in ks if not k.startswith('D:')]
        if ks:                                          # A key needs the game running: let it
            s.step('u:%X' % phys); s.steps(*ks); s.step('b:%X' % phys)     # go for the key, hold again
            held = s.wait_held(phys, st, ln)
        elif other and mid:                             # Exhume's step_loop, with a dump at OTHER's
            s.step('b:%X' % ob); s.step('u:%X' % phys)  # hold (after mon_check_catch: its flag still set)
            hm = s.wait_held(ob, st, ln, 20, 20); m = s.dump('mid', ds(4), 0xA1B0)
            mid.write('%d\t%d\t%s\n' % (i, hm, m[BSS[0] - 4:BSS[1] - 4].hex())); mid.flush()
            s.step('b:%X' % phys); s.step('u:%X' % ob); held = hm and s.wait_held(phys, st, ln, 20, 20)
        else: held = s.step_loop(phys, ob, st, ln) if other else s.step_frame(phys, st, ln, ms)
        d = s.dump('fr', ds(4), 0xA1B0)
        if trace:                                       # Pass, held, _BSS DS:791A-A1B3 in hex;
            bs = frames.map_bss(frames.MAP) if frames.MAP else BSS     # A mod's own range, and
            trace.write('%d\t%d\t%s\t%s\n' % (i, held, d[bs[0] - 4:bs[1] - 4].hex(),  # DS:0004 up to it
                                              d[:bs[0] - 4].hex())); trace.flush()   # (_DATA: hit boxes)
        b = lambda name: d[sym[name] - 4]
        sl = d[0x4C40 - 4:0x4C40 + 8]
        line = N.PATH + ' %02X cell %d tileu %02X slot0 %02X/%d/%02X next %02X' % (
            b(N.PATH), b(N.CELL), b(N.TILE_UNDER), sl[0], sl[1], sl[6], b(N.TILE_FRAME))
        if other:                                       # exact: log every pass, phase must alternate
            line = 'phase %d step %d ' % (b(N.PHASE), b(N.PATH_STEP)) + line
        if keys:                                        # The wall side (a wall hit)
            w = d[0x4C80 - 4:0x4C80 + 8]
            line += ' | %s %d wall %02X wslot0 %02X/%d/%02X wnext %02X' % (N.WALL_CELL,
                b(N.WALL_CELL), b(N.WALL), w[0], w[1], w[6], b(N.WALL_FRAME))
        if not out or out[-1] != line:
            out.append(line); log('%3d %s%s' % (i, '' if held else '(not held) ', line))
    return out


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog='play_pretty.py')
    ap.add_argument('--exe', default='build/LINK/out/BUMPY.EXE')
    ap.add_argument('--out', default='build/pretty/')
    ap.add_argument('--fifo')
    ap.add_argument('--password', default=PASSWORD, choices=WORLDS)
    ap.add_argument('--run', action='store_true', help='then start play and wait for the main loop')
    ap.add_argument('--map', help="the build's TLINK map (link.py --mod's BUMPY.MAP): holds at its IPs")
    ap.add_argument('--trace-mid', help='also trace _BSS at the hold in the --exact function (mon_check_catch)')
    ap.add_argument('--hold', nargs='?', const=N.LOOP_A, help='start play held in FUNC (mon_think)')
    ap.add_argument('--steps', type=int, default=0, help='with --hold, step N frames and log each change')
    ap.add_argument('--trace', help='write each step\'s _BSS to this file (tools/tracediff.py compares two)')
    ap.add_argument('--key', action='append', default=[], help='N:STEP, a key step before step N (the game runs for it); N:D:Key:P, exact: the key down while held at step N, up P passes later')
    ap.add_argument('--exact', nargs='?', const=N.LOOP_B,
                    help='exact steps, one loop pass each, holding at this later function in turn')
    ap.add_argument('--list', action='store_true', help='the live play sessions (pid, output), then exit')
    ap.add_argument('--stop', metavar='PID', help='end the play session with this pid (or "all"), then exit')
    a = ap.parse_args(argv)
    if a.list or a.stop:
        if a.stop == 'all':
            for pid, where in sessions(): print('stopped %d %s' % (pid, stop(pid)))
        elif a.stop:
            if not a.stop.isdigit(): raise SystemExit('--stop takes a pid or "all"')
            print('stopped %s %s' % (a.stop, stop(a.stop)))
        else:
            for pid, where in sessions(): print('%d %s' % (pid, where))
        return 0
    for what in ('out', 'trace', 'trace_mid'):                           # Outputs under build/ only
        if getattr(a, what): in_build(getattr(a, what), '--' + what.replace('_', '-'))
    os.makedirs(a.out, exist_ok=True)
    t = time.time()
    def log(*x): print('%5.0fs' % (time.time() - t), *x, flush=True)
    if a.map: frames.use_map(a.map, a.exe)           # A modding build's holds from its own map
    with started(a.exe, a.out, log, a.password) as s:          # The start retried in a new session
        if a.run: start_play(s, log)
        if a.hold:
            ph = hold_at_start(s, a.hold, log)
            tr = open(a.trace, 'w') if a.trace else None
            mi = open(a.trace_mid, 'w') if a.trace_mid else None
            if a.steps: step_frames(s, ph, a.steps, log, other=a.exact, keys=a.key, trace=tr, mid=mi)
            if tr: tr.close()
            if mi: mi.close()
        s.step('s:level')
        if a.fifo: serve(s, a.fifo)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
