#!/bin/bash
# トレイアイコンの表示を確認・有効化するスクリプト

echo "=== デスクトップランチャーのトレイアイコン確認 ==="
echo ""

# プロセスの確認
if pgrep -f "./launcher" > /dev/null; then
    echo "✓ ランチャープロセスは実行中です"
    ps aux | grep -E "\./launcher" | grep -v grep
else
    echo "✗ ランチャープロセスが見つかりません"
    echo "  起動してください: ./launch.sh"
    exit 1
fi

echo ""
echo "=== システムトレイの設定確認 ==="
echo ""
echo "Linux Mintでトレイアイコンを表示するには："
echo ""
echo "1. パネルを右クリック → 「パネルを編集」"
echo "2. システムトレイ（通知領域）をクリック"
echo "3. 「設定」ボタンをクリック"
echo "4. 「すべてのアイコンを表示」を有効にする"
echo "   または「desktop-launcher」を探して表示を有効にする"
echo ""
echo "または、以下のコマンドでシステムトレイの設定を開くこともできます："
echo "  cinnamon-settings applets"
echo ""
echo "=== アイコンの確認方法 ==="
echo ""
echo "1. システムトレイ（通常は右下）を確認"
echo "2. 通知領域のアイコンをクリックして展開"
echo "3. 「desktop-launcher」または「application-x-executable」アイコンを探す"
echo ""
echo "アイコンが見つからない場合："
echo "  - システムトレイの設定で「すべてのアイコンを表示」を有効にしてください"
echo "  - または、ランチャーを再起動してください: ./launch.sh"

