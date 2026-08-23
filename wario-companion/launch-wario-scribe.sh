#!/bin/sh
# Scribe layout: retain the 101px Kindle status bar, center a 3x
# 1536x1026 Mini vMac, and dock the companion directly beneath it.
set -eu

BIN_DIR=${WARIO_BIN_DIR:-/mnt/us/wario-scribe-test}
MINIVMAC="$BIN_DIR/minivmac-scribe"
COMPANION="$BIN_DIR/wario-companion-scribe"
SYSTEM_DISK="$BIN_DIR/system608.img"
MACPAINT_DISK="$BIN_DIR/macpaint.img"
MACWRITE_DISK="$BIN_DIR/macwrite.dsk"
CHROOT=${WARIO_CHROOT:-/opt/alpine-rootfs}

export DISPLAY=:0
lipc-set-prop -i com.lab126.powerd preventScreenSaver 1

# PID files make repeated launches deterministic even when Linux truncates a
# long executable name in comm(2), which makes pidof name matching unreliable.
for pidfile in /tmp/minivmac-scribe.pid /tmp/wario-companion-scribe.pid; do
	if [ -r "$pidfile" ]; then
		pid=$(cat "$pidfile")
		kill -0 "$pid" 2>/dev/null && kill "$pid" || true
	fi
done
for name in minivmac minivmac-scribe wario-companion \
	wario-companion-scribe wario-companion-scribe-next; do
	pids=$(pidof "$name" 2>/dev/null || true)
	[ -z "$pids" ] || kill $pids
done
sleep 2

"$MINIVMAC" "$SYSTEM_DISK" "$MACPAINT_DISK" "$MACWRITE_DISK" \
	>/tmp/minivmac-scribe.log 2>&1 &
echo $! >/tmp/minivmac-scribe.pid

# Wait for the X window, then place it below the Kindle status bar.
window=""
i=0
while [ "$i" -lt 20 ]; do
	window=$(
		chroot "$CHROOT" /usr/bin/env DISPLAY=:0 \
			/usr/bin/xdotool search --name net.gryphel.minivmac 2>/dev/null |
			tail -n 1
	) || true
	[ -z "$window" ] || break
	i=$((i + 1))
	sleep 1
done
[ -n "$window" ] || { echo "Mini vMac X window did not appear" >&2; exit 1; }
chroot "$CHROOT" /usr/bin/env DISPLAY=:0 \
	/usr/bin/xdotool windowsize "$window" 1860 1026
chroot "$CHROOT" /usr/bin/env DISPLAY=:0 \
	/usr/bin/xdotool windowmove "$window" 0 101

WARIO_COMPANION_HEIGHT=1454 "$COMPANION" \
	>/tmp/wario-companion-scribe.log 2>&1 &
echo $! >/tmp/wario-companion-scribe.pid
