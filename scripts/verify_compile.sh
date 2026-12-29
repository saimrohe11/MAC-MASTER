#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
STUBS="$ROOT/scripts/mingw_verify_stubs"
SYSROOT_INC="/usr/x86_64-w64-mingw32/include"
GPP_INC="/usr/lib/gcc/x86_64-w64-mingw32/13-win32/include/c++"
GPP_ARCH_INC="/usr/lib/gcc/x86_64-w64-mingw32/13-win32/include/c++/x86_64-w64-mingw32"

echo "[1/3] Checking design token synchronization..."
python3 "$ROOT/scripts/sync_tokens.py" --check

compile_mod() {
  local mod_path="$1"
  local mod_id="$2"
  echo "[compile] Checking $mod_path (Clang x86_64-w64-mingw32 + C++23)..."
  clang++ \
    -target x86_64-w64-mingw32 \
    -std=c++23 \
    -O2 \
    -DWINVER=0x0A00 \
    -D_WIN32_WINNT=0x0A00 \
    -D_WIN32_IE=0x0A00 \
    -DNTDDI_VERSION=0x0A000008 \
    -DUNICODE \
    -D_UNICODE \
    -D__USE_MINGW_ANSI_STDIO=0 \
    -DWH_MOD \
    -DWH_EDITING \
    -D"WH_MOD_ID=L\"$mod_id\"" \
    -D'WH_MOD_VERSION=L"1.0.0"' \
    -DWH_WINDHAWK_VERSION=0x01060100 \
    -isystem "$STUBS" \
    -isystem "$GPP_INC" \
    -isystem "$GPP_ARCH_INC" \
    -isystem "$SYSROOT_INC" \
    -include windhawk_api.h \
    -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers \
    -Wno-unknown-pragmas \
    -fsyntax-only \
    -x c++ "$mod_path"

  echo "[compile] Checking $mod_path (GCC MinGW-w64 x86_64-w64-mingw32-g++ object compile)..."
  local tmp_obj
  tmp_obj="$(mktemp /tmp/macmaster_XXXX.o)"
  x86_64-w64-mingw32-g++ \
    -std=c++23 \
    -O2 \
    -DWINVER=0x0A00 \
    -D_WIN32_WINNT=0x0A00 \
    -D_WIN32_IE=0x0A00 \
    -DNTDDI_VERSION=0x0A000008 \
    -DUNICODE \
    -D_UNICODE \
    -D__USE_MINGW_ANSI_STDIO=0 \
    -DWH_MOD \
    -DWH_EDITING \
    -D"WH_MOD_ID=L\"$mod_id\"" \
    -D'WH_MOD_VERSION=L"1.0.0"' \
    -DWH_WINDHAWK_VERSION=0x01060100 \
    -isystem "$STUBS" \
    -include windhawk_api.h \
    -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers \
    -Wno-unknown-pragmas \
    -c -x c++ "$mod_path" -o "$tmp_obj"
  local libs
  libs="$(sed -n 's|.*@compilerOptions ||p' "$mod_path" | head -n 1 | tr -d '\r')"
  local tmp_dll="${tmp_obj%.o}.dll"
  echo "[link]   Checking $mod_path ($libs)..."
  x86_64-w64-mingw32-g++ -shared "$tmp_obj" $libs -o "$tmp_dll"
  rm -f "$tmp_obj" "$tmp_dll"
}

if [[ -f "$ROOT/mods/mac-os-unified.wh.cpp" ]]; then
  compile_mod "$ROOT/mods/mac-os-unified.wh.cpp" "mac-os-unified"
fi

if [[ -f "$ROOT/mods/mac-os-genie.wh.cpp" ]]; then
  compile_mod "$ROOT/mods/mac-os-genie.wh.cpp" "mac-os-genie"
fi

echo "[OK] All present Windhawk mods verified cleanly!"
