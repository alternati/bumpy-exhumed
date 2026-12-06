# sys/: small services and glue (assembly)

- `TIMER.ASM`: PIT channel 0 at 500 Hz and an int 8 handler with six tick channels (channel 0 chains to
  the BIOS at its old rate, channel 1 runs 16 tick counters and four timeout slots, 2-5 belong to the
  speaker effects and the music). Handlers run after the EOI through a trampoline.
- `UNPACK.ASM`, segment 0C28h: unpacks game data in place, in layered passes (RLE, bitmask and other
  types; each pass has a 12-byte header with a check word). `ASMPROBE.ASM` is its last routine, kept apart
  as the assembler's fingerprint.
- `DOSMEM.ASM` (0CD5h), `HUGEPTR.ASM` (0CDAh), `RANDOM.ASM` (0CE5h): DOS memory blocks, huge-pointer
  arithmetic, the random numbers; each a far segment of its own.
- The stubs: `GFXSTUBS`, `FARSTUBS`, `MEMSTUBS`, `PTRSTUBS` (and `gfx/BLITSTUB`): near C-callable entries
  in `_TEXT` that move stack arguments into registers and call the far routine. The stack arguments have
  names (`a_*` equates before each routine).

The far segments save the registers and take register arguments: that is why C needs the stubs. Which
stubs shared a file in the original is not known (an earlier pass cut them by subject where the link allows).
