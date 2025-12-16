# Desktop Launcher

Linux Mintのシステムトレイに表示されるアプリケーションランチャーです。

C++とGTK3、AppIndicatorを使用して実装されています。

**リポジトリ**: https://github.com/watawatan1984/desktop-launcher

## 機能

- システムトレイにアイコンを表示
- カスタマイズ可能なアプリ一覧
- 設定ファイルの自動監視とメニュー更新
- 自動起動対応

## ビルド要件

- C++11対応コンパイラ（g++）
- GTK3開発ライブラリ（libgtk-3-dev）
- AppIndicator3開発ライブラリ（libayatana-appindicator3-dev または libappindicator3-dev）

## インストール

```bash
# リポジトリをクローン
git clone https://github.com/watawatan1984/desktop-launcher.git ~/.local/share/desktop-launcher
cd ~/.local/share/desktop-launcher

# ビルド
./build.sh

# 自動起動を設定
cp desktop-launcher-autostart.desktop ~/.config/autostart/
```

## 自動起動

再起動後、自動的に起動します。設定ファイルは `~/.config/autostart/desktop-launcher-autostart.desktop` にあります。

自動起動を無効にするには：
```bash
rm ~/.config/autostart/desktop-launcher-autostart.desktop
```

自動起動を再有効化するには：
```bash
cp ~/.local/share/desktop-launcher/desktop-launcher-autostart.desktop ~/.config/autostart/
```

## 使い方

### 手動起動

```bash
~/.local/share/desktop-launcher/launch.sh
```

### アプリの追加・編集

設定ファイル: `~/.config/desktop-launcher/apps.json`

メニューから「設定を開く」を選択するか、直接編集してください。

**詳細な設定方法**: [APP_SETUP_GUIDE.md](APP_SETUP_GUIDE.md) を参照してください。

#### 簡単な例

```json
[
  {
    "name": "VS Code",
    "command": "code",
    "icon": "code"
  },
  {
    "name": "マイスクリプト",
    "command": "python3 /home/wata/scripts/myapp.py",
    "icon": "text-x-python"
  }
]
```

### トレイアイコンの確認

```bash
~/.local/share/desktop-launcher/check-tray.sh
```

## 再ビルド

```bash
cd ~/.local/share/desktop-launcher
./build.sh
```

## アンインストール

1. 自動起動を無効化：
```bash
rm ~/.config/autostart/desktop-launcher-autostart.desktop
```

2. プロセスを停止：
```bash
pkill -f "desktop-launcher/launcher"
```

3. ファイルを削除：
```bash
rm -rf ~/.local/share/desktop-launcher
rm -rf ~/.config/desktop-launcher
```
