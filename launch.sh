#!/bin/bash
# デスクトップランチャーの起動スクリプト

cd "$(dirname "$0")"

# 実行ファイルが存在しない場合はビルド
if [ ! -f "./launcher" ]; then
    echo "実行ファイルが見つかりません。ビルドします..."
    ./build.sh
fi

# AppIndicatorが確実に表示されるように環境変数を設定
export XDG_CURRENT_DESKTOP=Unity:Unity7:GNOME
export APPINDICATOR_FORCE_GTK_MENU=1

# 既存のプロセスを停止
pkill -f "./launcher" 2>/dev/null
sleep 0.5

# ランチャーを起動
# 自動起動時は出力を抑制（環境変数で判定）
if [ -z "$AUTOSTART" ]; then
    echo "デスクトップランチャーを起動しています..."
    ./launcher 2>&1 &
    LAUNCHER_PID=$!
    
    # 少し待ってからプロセスの状態を確認
    sleep 1
    if ps -p $LAUNCHER_PID > /dev/null; then
        echo "✓ ランチャーが起動しました (PID: $LAUNCHER_PID)"
        echo "トレイアイコンを確認してください。"
        echo "アイコンが表示されない場合は、システムトレイの設定を確認してください。"
    else
        echo "✗ ランチャーの起動に失敗しました"
        exit 1
    fi
else
    # 自動起動時は出力を抑制
    ./launcher > /dev/null 2>&1 &
fi

