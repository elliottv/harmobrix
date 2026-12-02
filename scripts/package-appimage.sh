set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION="${VERSION:?VERSION is required}"
ARCH="${ARCH:-x86_64}"
OUT_DIR="${OUT_DIR:-$ROOT/dist}"
BIN="${1:-$ROOT/bin/harmobrix}"
ICON="${ICON:-$ROOT/icons/icon.png}"

APPDIR="$ROOT/build/AppDir"
TOOL="${APPIMAGETOOL:-$ROOT/build/appimagetool-$ARCH.AppImage}"

rm -rf "$APPDIR"
mkdir -p "$APPDIR/usr/bin"
mkdir -p "$APPDIR/usr/share/applications"
mkdir -p "$APPDIR/usr/share/icons/hicolor/512x512/apps"

install -m 755 "$BIN" "$APPDIR/usr/bin/harmobrix"
install -m 644 "$ICON" "$APPDIR/usr/share/icons/hicolor/512x512/apps/harmobrix.png"
install -m 644 "$ICON" "$APPDIR/harmobrix.png"
ln -s harmobrix.png "$APPDIR/.DirIcon"

cat > "$APPDIR/harmobrix.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=Harmobrix
GenericName=Harmobrix
Comment=A take on the classic brick-breaker formula with neon vector graphics and a reactive synth soundtrack.
Exec=harmobrix
Icon=harmobrix
Terminal=false
Categories=Game;ArcadeGame;
Keywords=harmobrix;arcade;game;
X-AppImage-Version=$VERSION
EOF

cat > "$APPDIR/AppRun" <<'EOF'
#!/bin/sh
set -e
HERE="$(dirname "$(readlink -f "$0")")"
exec "$HERE/usr/bin/harmobrix" "$@"
EOF
chmod +x "$APPDIR/AppRun"

if [[ ! -x "$TOOL" ]]; then
    mkdir -p "$(dirname "$TOOL")"
    curl -fsSL --retry 3 -o "$TOOL" \
        "https://github.com/AppImage/appimagetool/releases/download/continuous/appimagetool-$ARCH.AppImage"
    chmod +x "$TOOL"
fi

RUNTIME="${RUNTIME:-$ROOT/build/runtime-$ARCH}"
if [[ ! -f "$RUNTIME" ]]; then
    mkdir -p "$(dirname "$RUNTIME")"
    curl -fsSL --retry 3 -o "$RUNTIME" \
        "https://github.com/AppImage/type2-runtime/releases/download/continuous/runtime-$ARCH"
fi

mkdir -p "$OUT_DIR"
OUTPUT="$OUT_DIR/Harmobrix-$VERSION-$ARCH.AppImage"
rm -f "$OUTPUT"

APPIMAGE_EXTRACT_AND_RUN=1 ARCH="$ARCH" "$TOOL" \
    --no-appstream --runtime-file "$RUNTIME" "$APPDIR" "$OUTPUT"

