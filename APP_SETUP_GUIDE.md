# アプリの追加方法ガイド

ランチャーにアプリを追加する方法を説明します。

## 設定ファイルの場所

`~/.config/desktop-launcher/apps.json`

## 設定ファイルの形式

```json
[
  {
    "name": "表示名",
    "command": "起動コマンド",
    "icon": "アイコン名"
  }
]
```

## 1. インストール済みアプリの追加

### 基本的な方法

ターミナルで起動できるコマンドをそのまま使用します。

```json
{
  "name": "VS Code",
  "command": "code",
  "icon": "code"
}
```

### コマンドの確認方法

アプリがどのコマンドで起動するか確認するには：

```bash
# コマンドが存在するか確認
which code
which firefox
which nemo

# または
command -v code
```

### よく使うアプリの例

```json
[
  {
    "name": "VS Code",
    "command": "code",
    "icon": "code"
  },
  {
    "name": "Chrome",
    "command": "google-chrome",
    "icon": "google-chrome"
  },
  {
    "name": "Firefox",
    "command": "firefox",
    "icon": "firefox"
  },
  {
    "name": "Thunderbird",
    "command": "thunderbird",
    "icon": "thunderbird"
  },
  {
    "name": "LibreOffice Writer",
    "command": "libreoffice --writer",
    "icon": "libreoffice-writer"
  },
  {
    "name": "GIMP",
    "command": "gimp",
    "icon": "gimp"
  },
  {
    "name": "VLC",
    "command": "vlc",
    "icon": "vlc"
  }
]
```

### フルパスが必要な場合

コマンドがPATHに含まれていない場合：

```json
{
  "name": "カスタムアプリ",
  "command": "/usr/local/bin/myapp",
  "icon": "application-x-executable"
}
```

## 2. 自作アプリ・スクリプトの追加

### Pythonスクリプト

```json
{
  "name": "マイスクリプト",
  "command": "python3 /home/wata/scripts/my_script.py",
  "icon": "text-x-python"
}
```

### Bashスクリプト

```json
{
  "name": "バックアップスクリプト",
  "command": "bash /home/wata/scripts/backup.sh",
  "icon": "application-x-executable"
}
```

### 実行権限があるスクリプト

```json
{
  "name": "マイツール",
  "command": "/home/wata/scripts/mytool.sh",
  "icon": "application-x-executable"
}
```

### 特定のディレクトリで実行

```json
{
  "name": "プロジェクト起動",
  "command": "cd /home/wata/projects/myproject && python3 main.py",
  "icon": "folder"
}
```

### 環境変数を設定して実行

```json
{
  "name": "開発環境",
  "command": "env NODE_ENV=development /home/wata/projects/app/start.sh",
  "icon": "application-x-executable"
}
```

## 3. 複雑なコマンドの実行

### 複数のコマンドを実行

```json
{
  "name": "サーバー起動",
  "command": "bash -c 'cd /home/wata/project && npm start'",
  "icon": "application-x-executable"
}
```

### ターミナルで実行（GUIアプリではない場合）

```json
{
  "name": "ログ確認",
  "command": "gnome-terminal -- bash -c 'tail -f /var/log/app.log; exec bash'",
  "icon": "utilities-terminal"
}
```

## 4. アイコンの設定

### アイコン名の確認方法

```bash
# アイコンブラウザを起動
gtk3-icon-browser

# または、システムのアイコンテーマから選択
```

### よく使うアイコン名

- `application-x-executable` - 実行ファイル（デフォルト）
- `folder` - フォルダ
- `text-editor` - テキストエディタ
- `utilities-terminal` - ターミナル
- `web-browser` - ブラウザ
- `preferences-system` - システム設定
- `text-x-python` - Python
- `text-x-script` - スクリプト
- `code` - VS Code
- `firefox` - Firefox
- `google-chrome` - Chrome

### アプリ固有のアイコン

多くのアプリは、アプリ名と同じアイコン名を持っています：

```json
{
  "name": "VS Code",
  "command": "code",
  "icon": "code"  // アプリ名と同じ
}
```

## 5. 実際の設定例

完全な設定ファイルの例：

```json
[
  {
    "name": "ファイルマネージャー",
    "command": "nemo",
    "icon": "folder"
  },
  {
    "name": "VS Code",
    "command": "code",
    "icon": "code"
  },
  {
    "name": "ターミナル",
    "command": "gnome-terminal",
    "icon": "utilities-terminal"
  },
  {
    "name": "Firefox",
    "command": "firefox",
    "icon": "firefox"
  },
  {
    "name": "マイPythonスクリプト",
    "command": "python3 /home/wata/scripts/myapp.py",
    "icon": "text-x-python"
  },
  {
    "name": "プロジェクト起動",
    "command": "bash -c 'cd /home/wata/projects/myproject && npm start'",
    "icon": "folder"
  },
  {
    "name": "カスタムツール",
    "command": "/home/wata/bin/mytool",
    "icon": "application-x-executable"
  }
]
```

## 6. 設定ファイルの編集方法

### 方法1: ランチャーメニューから

1. トレイアイコンを右クリック
2. 「設定を開く」を選択
3. エディタで編集
4. 保存（自動的にメニューが更新されます）

### 方法2: 直接編集

```bash
# エディタで開く
xed ~/.config/desktop-launcher/apps.json

# または
nano ~/.config/desktop-launcher/apps.json
```

## 7. トラブルシューティング

### アプリが起動しない場合

1. **コマンドが正しいか確認**
   ```bash
   # ターミナルで直接実行してみる
   code
   firefox
   ```

2. **フルパスを指定**
   ```bash
   which code
   # 例: /usr/bin/code
   ```
   結果をそのまま使用：
   ```json
   {
     "name": "VS Code",
     "command": "/usr/bin/code",
     "icon": "code"
   }
   ```

3. **実行権限を確認**
   ```bash
   chmod +x /path/to/script.sh
   ```

4. **環境変数を確認**
   特定の環境変数が必要な場合：
   ```json
   {
     "name": "アプリ",
     "command": "env PATH=/custom/path:$PATH /path/to/app",
     "icon": "application-x-executable"
   }
   ```

### アイコンが表示されない場合

1. アイコン名が正しいか確認
2. `application-x-executable` を試す（汎用アイコン）
3. `gtk3-icon-browser` で利用可能なアイコンを確認

## 8. 便利なヒント

### よく使うアプリを上に配置

設定ファイルの順序がメニューの表示順になります。

### グループ分け（セパレータで区切る）

現在の実装ではセパレータはサポートされていませんが、名前で区別できます：

```json
[
  { "name": "--- システム ---", "command": "echo", "icon": "preferences-system" },
  { "name": "ファイルマネージャー", "command": "nemo", "icon": "folder" },
  { "name": "--- 開発 ---", "command": "echo", "icon": "code" },
  { "name": "VS Code", "command": "code", "icon": "code" }
]
```

### デスクトップエントリから情報を取得

既存のデスクトップエントリから情報を取得：

```bash
# デスクトップエントリを検索
find /usr/share/applications -name "*.desktop" | grep -i code

# 内容を確認
cat /usr/share/applications/code.desktop | grep -E "^(Name|Exec|Icon)="
```

## まとめ

- **インストール済みアプリ**: コマンド名をそのまま使用
- **自作スクリプト**: フルパスを指定
- **複雑なコマンド**: `bash -c` を使用
- **アイコン**: アプリ名と同じか、`gtk3-icon-browser` で確認

設定ファイルを保存すると、約2秒後に自動的にメニューが更新されます。

