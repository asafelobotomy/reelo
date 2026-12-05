#!/bin/sh
# Builds reelo-x86_64.AppImage into dist/. Runs as root in an Arch Linux container (CI:
# .github/workflows/appimage.yml): the app is built and installed to /usr from this checkout
# with Arch's packages, then quick-sharun (pkgforge-dev's Anylinux AppImages, pinned below)
# copies it with every library it loads, the C library and loader included, so the AppImage
# runs on any distribution, old or new. The AUR stays the main way to install.
set -eu
cd "$(dirname "$0")/../.."
here=packaging/appimage
. "$here/app.conf"

pacman -Syu --noconfirm --needed base-devel git wget curl file patchelf strace $PACKAGES
build_app

QS_REV=0296afe2239405a2d944fa3e3486ac007637d4fa
QS_SHA=1c7952dc6f1f7e776fc9d228148f51f0b2164f05f268adeca750fcd7f63648c4
curl -fsSL -o /tmp/quick-sharun \
    "https://raw.githubusercontent.com/pkgforge-dev/Anylinux-AppImages/$QS_REV/useful-tools/quick-sharun.sh"
echo "$QS_SHA  /tmp/quick-sharun" | sha256sum -c -
chmod +x /tmp/quick-sharun

export DESKTOP ICON OUTPATH="$PWD/dist" OUTNAME="$NAME-x86_64.AppImage" APPDIR=/tmp/AppDir
mkdir -p dist
# shellcheck disable=SC2086 # BINS is a list
/tmp/quick-sharun $BINS
/tmp/quick-sharun --make-appimage
ls -l "dist/$OUTNAME"
