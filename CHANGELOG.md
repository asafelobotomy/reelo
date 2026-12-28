# Changelog

## 0.5.1 — 2026-12-28

- **Videos from the web come in a format your graphics card can play.** Sites such as YouTube offer the same video in several formats, and the newest, AV1, was picked first even on a card that can't decode it, so the processor did the work and big videos could stutter. reelo now asks the card what it can decode and prefers that at the same size and frame rate. A card that decodes AV1 still gets it, and so does a video that comes in nothing else.

## 0.5.0 — 2026-12-26

- **Playlist files open as their items.** An .m3u, .m3u8 or .pls file now fills the queue with what it names, so every item shows in the queue and Next, Previous and playing on to the next one work. Before, the whole list was one item. Paths in the list are found from the list's own folder, lists written on Windows or in an old encoding are read too, and items that are missing are left out. A live-stream manifest (.m3u8 from a streaming site) still plays as one video. The Open window offers playlists as well.

## 0.4.0 — 2026-12-26

- **On uQ the screen stays on while a video plays.** reelo asked a service that nothing on uQ runs, so the screen could dim and lock in the middle of a film unless "media blocks the lock" was set. It now asks the desktop portal first, which uQ answers by holding off dimming, the lock, screens off and suspend until the video pauses or ends. Other desktops are asked the old way when they have no portal.
- **A list of keyboard shortcuts.** F1, or Keyboard shortcuts on the start page.
- **Ctrl+comma opens the settings**, reelo's page in uQ Settings.

## 0.3.0 — 2026-12-23

- **Every button can be reached with the keyboard.** Tab goes through the buttons, the timeline, the volume and the queue, and a ring shows where you are. Enter or Space presses a button, Left and Right move the timeline or the volume, and Delete takes a video out of the queue. The controls stay in sight while you are on them; Escape puts the keyboard back on the video.

## 0.2.6 — 2026-12-22

- **Text from outside, such as a file name or a track title, is shown as plain text.** Before, text written like a web page could make the app load a picture from the internet.

## 0.2.5 — 2026-12-22

- **Scroll bars are thin and stay where you can see them.** Every list shows a thin scroll bar while there is more than fits, in uQ's colours and with room of its own, so it never covers a row. Settings › Look and layouts › Windows in uQ sets how wide it is and whether it hides until you scroll (uQ 0.3.112 or newer).

## 0.2.4 — 2026-12-22

- Every problem this app can report has a way out in uQ's Settings › Problems: a button that fixes it, a page to open or a command to copy. A crash record can be read only by you.

## 0.2.3 — 2026-12-22

- **Changed settings stand out.** On the app's page in uQ Settings, a setting that isn't at its default is tinted, and a button beside it says what the default is and puts it back.

## 0.2.2 — 2026-12-11

- **Settings page looks like uQ's own.** An icon on every setting row in its uQ Settings page, as uQ's own rows have.

## 0.2.1 — 2026-12-11

- Menus and buttons come from uQ's shared controls (uq-qml 1.0.0), so they look and behave as in the other uQ apps.
- Settings and Make default use uQ's shared code (uq-qtapp 1.0.0) to read and write the settings file and `mimeapps.list`; the keys and file types are unchanged.

## 0.2.0 — 2026-12-05

- **An AppImage for any distribution.** Each release also gets `reelo-x86_64.AppImage`: reelo built on Arch with every library it loads (Qt, libmpv, the C library and loader) inside, so the one file runs on old and new distributions alike. CI builds it on every pull request, then launches it on Ubuntu and checks that it opens a window and follows a uQ theme change. Video pages need `yt-dlp` on the system.
- **A Flatpak for other distributions.** Each release gets `reelo.flatpak`, built on Flathub's KDE runtime (6.11). libmpv, its helpers and yt-dlp are built into it. CI builds it on every pull request, installs it and checks that it opens a window and follows a uQ theme change. The AUR package stays the way to install on Arch.
- **Make default works from a Flatpak.** Inside a Flatpak the app writes the host's `~/.config/mimeapps.list`, not its own sandbox copy.
- **uq-theme 1.2.0.** Inside a Flatpak the app reads uQ's theme from the host's `~/.local/state/uq`, not its own sandbox folder.

## 0.1.7 — 2026-12-04

- **A choice looks the same as everywhere in uQ.** The item playing in the queue and the chosen subtitle or audio track are a solid fill in the accent colour with a frame. The row or menu entry under the pointer or the keyboard is the same fill and frame seen through, on the start page's recent list too (uQ's `UqPick`, from `uq-consts` 1.1.0).

## 0.1.6 — 2026-12-03

- **The AUR package says which versions of uQ's family it works with.** The 0.1.5 package was cut before that line was added, so `reelo` and `reelo-bin` on the AUR declared no conflicts with older uQ packages; this release carries it (found in the 2026-12-03 audit).
- The AUR package no longer runs the test suite while it installs, and a prebuilt `reelo-bin` is built with each release.

## 0.1.5 — 2026-11-22

- **reelo follows uQ's Reduce motion** and takes its look from uQ's shared theme base. `qml/Theme.qml` is now `UqThemeBase` (vendored unchanged from uQ's `native/uq-consts`, uq-consts 1.0.0), so its colours, corners, type scale and speeds are the same as uQ's other apps. Headings are 1.5× the body size (was 1.6×), small text is 1 pt below the body (was 1.5 pt), and inner corners use `radiusControl`.
- uq-theme 1.1.0 (reads `tokens.json`'s `motion`) and uq-diag 1.0.1. CI checks every vendored kit and the problem codes with one script, `scripts/check-uq-native.sh`, from `uq/native.toml`; it replaces `check-uq-theme.sh`, `check-uq-diag.sh` and `check-diag-codes.sh`.

## 0.1.4 — 2026-11-22

- **reelo's problems show in uQ.** reelo uses uQ's shared uq-diag module (`src/uqdiag.*`, uq-diag 1.0.0): a crash leaves a crash record (with a backtrace) that uQ 0.3.35 lists on Settings › Problems with a report to copy, and its warnings log in uQ's format with codes (`REELO-001` video couldn't start, `REELO-002` mpv turned down a setting, `REELO-003` media keys may not reach reelo) that `uqctl explain` and the Problems page explain from `/usr/share/uq/diag/reelo.toml`. CI checks the vendored copy and that the codes and the list agree.

## 0.1.3 — 2026-11-22

- **Moves like the desktop.** Hover and press colours fade in 100 ms instead of snapping, and fades, slides and toasts use uQ's shell speeds (100, 140 and 220 ms) with an ease-out curve instead of a mix of 70 to 250 ms and linear easing. The speeds are `Theme.motionFast`, `motionBase`, `motionSlow` and `Theme.easing`, matching uQ's `shell/core/Motion.qml`.

## 0.1.2 — 2026-11-21

- Follows the uQ theme through uQ's shared uq-theme module (`src/uqtheme.*`, uq-theme 1.0.0) instead of
  its own copy. It also catches uQ swapping the whole theme folder. A theme missing colours now
  counts as no theme (reelo's own dark palette), as in uQ's other apps.

## 0.1.1 — 2026-11-21

- One window per session: opening a video or song while reelo is open plays it in that window
  and brings it forward, instead of starting a second player. `reelo --new-window FILE` still
  opens another.

## 0.1.0 — 2026-11-20

First release.

- libmpv in a Qt Quick window that follows uQ's theme live (colours, corners, fonts).
- Start screen with the newest videos and music in the library folder (`~/Downloads`).
- Queue of the folder's media in natural order; next/previous; drag and drop.
- Resume where you stopped; subtitle and audio track menus; speed; frame stepping.
- MPRIS 2 for uQ's media widget, `playerctl` and media keys.
- Keeps the screen on while a video plays.
- `reelo config`, `reelo default`, `reelo library` and a uQ Settings page.
