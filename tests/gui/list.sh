#!/bin/sh
# Opens a playlist file in the real app (Xvfb, private session bus) and checks over MPRIS that
# its items play in the list's order, that Next walks them, that a file beside them which the
# list does not name stays out, and that a .pls opens the same way.
# Needs: xorg-server-xvfb, dbus, playerctl, ffmpeg.
#
#   sh tests/gui/list.sh BUILD_DIR
set -eu
build=${1:?usage: list.sh BUILD_DIR}
work=$(mktemp -d)
trap 'kill $(jobs -p) 2>/dev/null || true; fusermount3 -uz "$work/home/.cache/doc" 2>/dev/null || true; rm -rf "$work" 2>/dev/null || true' EXIT

export HOME="$work/home" XDG_CONFIG_HOME="$work/home/.config" XDG_STATE_HOME="$work/home/.local/state"
export DISPLAY=:96 QT_QPA_PLATFORM=xcb QT_FORCE_STDERR_LOGGING=1 REELO_MPV_OPTIONS=ao=null
mkdir -p "$XDG_CONFIG_HOME/reelo" "$work/media/disc 2"
printf '{"library": "%s"}\n' "$work/media" > "$XDG_CONFIG_HOME/reelo/config.json"

tone() { ffmpeg -loglevel error -f lavfi -i "sine=frequency=$1:duration=30" -metadata title="$2" "$3"; }
tone 220 Alpha "$work/media/a.opus"
tone 330 Beta "$work/media/disc 2/b.opus"
tone 440 Stranger "$work/media/c.opus"
printf '#EXTM3U\r\n#EXTINF:30,Beta\r\ndisc 2/b.opus\r\nmissing.opus\r\n#EXTINF:30,Alpha\r\na.opus\r\n' > "$work/media/mix.m3u"
printf '[playlist]\nFile1=a.opus\nFile2=disc 2/b.opus\nNumberOfEntries=2\n' > "$work/media/mix.pls"

Xvfb :96 -noreset -screen 0 1280x800x24 >/dev/null 2>&1 &
sleep 1
eval "$(dbus-launch --sh-syntax)"

fail() { echo "FAIL: $*"; echo "--- reelo's output"; cat "$work/log"; exit 1; }
wait_for() { # seconds, description, command...
    t=$1; what=$2; shift 2
    i=0
    until "$@" >/dev/null 2>&1; do
        i=$((i + 1)); [ $i -lt $((t * 4)) ] || fail "$what"; sleep 0.25
    done
}
title() { playerctl -p reelo metadata title 2>/dev/null; }
can_next() { [ "$(dbus-send --session --print-reply --dest=org.mpris.MediaPlayer2.reelo /org/mpris/MediaPlayer2 \
    org.freedesktop.DBus.Properties.Get string:org.mpris.MediaPlayer2.Player string:CanGoNext | grep -c 'boolean true')" = 1 ]; }
quit() {
    dbus-send --session --type=method_call --dest=org.mpris.MediaPlayer2.reelo /org/mpris/MediaPlayer2 org.mpris.MediaPlayer2.Quit
    wait_for 8 "quits over MPRIS" sh -c "! kill -0 $pid"
}

"$build/reelo" "$work/media/mix.m3u" >"$work/log" 2>&1 &
pid=$!
wait_for 15 "reelo on the session bus" playerctl -p reelo status
wait_for 15 "the list's first item plays" sh -c '[ "$(playerctl -p reelo metadata title)" = Beta ]'
can_next || fail "the list's second item is not queued"
playerctl -p reelo next
wait_for 8 "Next plays the list's second item" sh -c '[ "$(playerctl -p reelo metadata title)" = Alpha ]'
sleep 0.5
can_next && fail "something the list does not name was queued (the folder's other file, or the missing one)"
quit

"$build/reelo" "$work/media/mix.pls" >>"$work/log" 2>&1 &
pid=$!
wait_for 15 "reelo on the session bus again" playerctl -p reelo status
wait_for 15 "the .pls's first item plays" sh -c '[ "$(playerctl -p reelo metadata title)" = Alpha ]'
playerctl -p reelo next
wait_for 8 "Next plays the .pls's second item" sh -c '[ "$(playerctl -p reelo metadata title)" = Beta ]'
quit

if grep -E "ReferenceError|TypeError|Unable to assign|is not a type|is not installed|refused" "$work/log"; then
    fail "QML or mpv errors in the log"
fi
echo "list test passed"
