#!/bin/bash
# デスクトップランチャーのビルドスクリプト

cd "$(dirname "$0")"

echo "必要なパッケージを確認しています..."

# 必要なパッケージの確認
missing_packages=()

if ! pkg-config --exists gtk+-3.0 2>/dev/null; then
    missing_packages+=("libgtk-3-dev")
fi

# まずayatana-appindicatorを確認、なければappindicator3を確認
if ! pkg-config --exists ayatana-appindicator3-0.1 2>/dev/null && ! pkg-config --exists appindicator3-0.1 2>/dev/null; then
    if pkg-config --exists ayatana-appindicator3-0.1 2>/dev/null; then
        # 何もしない（ayatanaが利用可能）
        :
    else
        missing_packages+=("libayatana-appindicator3-dev または libappindicator3-dev")
    fi
fi

if [ ${#missing_packages[@]} -ne 0 ]; then
    echo "以下のパッケージをインストールしてください："
    for pkg in "${missing_packages[@]}"; do
        echo "  - $pkg"
    done
    echo ""
    echo "インストールコマンド："
    echo "sudo apt-get install ${missing_packages[*]}"
    exit 1
fi

echo "✓ すべての必要なパッケージがインストールされています"
echo ""
echo "ビルドを開始します..."

make clean
make

if [ $? -eq 0 ]; then
    echo ""
    echo "✓ ビルドが完了しました！"
    echo "実行するには: ./launcher"
else
    echo ""
    echo "✗ ビルドに失敗しました"
    exit 1
fi

