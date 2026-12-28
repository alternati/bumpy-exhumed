# disk/: files and disks (C)

`DISKIO.C`, file N of the original (compiled without stack checks, unlike the game's files): files by
their index in a table the caller sets, reads and writes in chunks of FA00h bytes through a huge pointer,
drive and directory calls, the critical-error handler, `disk_check` for the disk-swap prompt, and
`video_mode_set` (int 10h). It needs only the C library. One likely bug of the original is in file_open
(docs/FINDINGS.md).
