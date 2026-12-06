# input/: joystick, keyboard, mouse (assembly)

- `JOYKEY.ASM`: logical joysticks defined by tables (a real stick on the game port, timed with PIT channel
  0, or keys), and an int 9 handler that keeps a key-down table and can call a hook. The C code reads one
  byte of direction and fire bits (`enum joy_bits` in bumpy.h: up, down, left, right, fire).
- `MOUSE.ASM`: the int 33h calls; the game only tests for a mouse at start-up.

Both are linked into the C code's `_TEXT`. Open: JOYKEY has 6 record accesses by number and uses `@@`
labels, so tools/jtscan.py cannot probe it (read by eye: no numeric code-offset table).
