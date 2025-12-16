#!/bin/bash
# 初回コミットとプッシュ用スクリプト

cd "$(dirname "$0")"

echo "=== Git初回コミットとプッシュ ==="
echo ""

# ユーザー情報の確認
if [ -z "$(git config user.name)" ] || [ -z "$(git config user.email)" ]; then
    echo "Gitユーザー情報が設定されていません。"
    echo "以下のコマンドで設定してください："
    echo "  git config --global user.name \"Your Name\""
    echo "  git config --global user.email \"your.email@example.com\""
    exit 1
fi

echo "現在のGit設定:"
echo "  ユーザー名: $(git config user.name)"
echo "  メール: $(git config user.email)"
echo ""

# 変更があるか確認
if [ -z "$(git status --porcelain)" ]; then
    echo "コミットする変更がありません。"
    exit 0
fi

# コミット
echo "コミット中..."
git add .
git commit -m "Initial commit: Desktop Launcher for Linux Mint"
if [ $? -eq 0 ]; then
    echo "✓ コミットが完了しました"
else
    echo "✗ コミットに失敗しました"
    exit 1
fi

echo ""
echo "=== リモートリポジトリの設定 ==="
echo ""

# リモートが設定されているか確認
if git remote | grep -q "^origin$"; then
    echo "リモートリポジトリ 'origin' が既に設定されています。"
    REMOTE_URL=$(git remote get-url origin)
    echo "URL: $REMOTE_URL"
    echo ""
    read -p "プッシュしますか？ (y/n): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        git push -u origin main
    else
        echo "プッシュをスキップしました。"
    fi
else
    echo "リモートリポジトリが設定されていません。"
    echo ""
    echo "リモートリポジトリを追加するには："
    echo "  git remote add origin <repository-url>"
    echo ""
    echo "その後、このスクリプトを再実行するか、以下を実行してください："
    echo "  git push -u origin main"
fi
