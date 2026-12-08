#!/usr/bin/env python3
"""The environment a recorded session replays with: exhume.toml's [replay.session_env] for
the session whose recording sessions/sN/RECORD.OUT is (tests/replay/NAME.rec links to it), for the
controls that replay sessions/*/RECORD.OUT themselves rather than through Exhume's replay.py, which
applies it (portreplay.sh, portasan.sh, gameopts.sh). Session 12 (menus) desyncs without it.

    python3 tools/session_env.py sN           NAME=value ... (nothing for most sessions), for env(1)
    python3 tools/session_env.py sN --names   NAME ..., for replaydos.mjs --env NAME"""
import glob, os, sys, tomllib

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def session_env(sdir):
    envs = tomllib.load(open(os.path.join(root, 'exhume.toml'), 'rb')).get('replay', {}).get('session_env', {})
    want = os.path.realpath(os.path.join(root, 'sessions', sdir, 'RECORD.OUT'))
    for rec in glob.glob(os.path.join(root, 'tests', 'replay', '*.rec')):
        if os.path.realpath(rec) in (want, want + '.xz'):
            return envs.get(os.path.splitext(os.path.basename(rec))[0], {})
    return {}


if __name__ == '__main__':
    e = session_env(sys.argv[1])
    print(' '.join(e) if sys.argv[2:] == ['--names'] else ' '.join(f'{k}={v}' for k, v in e.items()))
