# Git初回コミットとプッシュ手順

## 1. Gitユーザー情報の設定（未設定の場合）

```bash
git config --global user.name "Your Name"
git config --global user.email "your.email@example.com"
```

## 2. 初回コミット

```bash
cd ~/.local/share/desktop-launcher
git add .
git commit -m "Initial commit: Desktop Launcher for Linux Mint"
```

## 3. リモートリポジトリの追加とプッシュ

### GitHubの場合

```bash
# リモートリポジトリを作成後
git remote add origin https://github.com/your-username/desktop-launcher.git
git push -u origin main
```

### その他のGitホスティングサービスの場合

```bash
git remote add origin <repository-url>
git push -u origin main
```

## 注意事項

- ビルド成果物（`launcher`）は`.gitignore`に含まれているため、コミットされません
- 設定ファイル（`~/.config/desktop-launcher/apps.json`）はユーザー固有のため、リポジトリには含まれていません

