#!/bin/bash
# 必要なパッケージの確認スクリプト

echo "必要なパッケージを確認しています..."

missing_packages=()

# Python3の確認
if ! command -v python3 &> /dev/null; then
    missing_packages+=("python3")
fi

# GTK3の確認
if ! python3 -c "import gi; gi.require_version('Gtk', '3.0'); from gi.repository import Gtk" 2>/dev/null; then
    missing_packages+=("python3-gi python3-gi-cairo gir1.2-gtk-3.0")
fi

# AppIndicator3の確認
if ! python3 -c "import gi; gi.require_version('AppIndicator3', '0.1'); from gi.repository import AppIndicator3" 2>/dev/null; then
    missing_packages+=("gir1.2-appindicator3-0.1")
fi

if [ ${#missing_packages[@]} -eq 0 ]; then
    echo "✓ すべての必要なパッケージがインストールされています"
    exit 0
else
    echo "以下のパッケージをインストールしてください："
    for pkg in "${missing_packages[@]}"; do
        echo "  - $pkg"
    done
    echo ""
    echo "インストールコマンド："
    echo "sudo apt-get install ${missing_packages[*]}"
    exit 1
fi

