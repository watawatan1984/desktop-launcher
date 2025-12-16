#include <gtk/gtk.h>
#ifdef HAVE_AYATANA
#include <libayatana-appindicator/app-indicator.h>
#else
#include <libappindicator/app-indicator.h>
#endif
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <pwd.h>
#include <sys/stat.h>
#include <sys/types.h>

struct App {
    std::string name;
    std::string command;
    std::string icon;
};

class DesktopLauncher {
private:
    std::vector<App> apps;
    std::string config_file;
    
public:
    AppIndicator* indicator;
    GtkWidget* menu;
    
    std::string get_home_dir() {
        const char* home = getenv("HOME");
        if (home) return std::string(home);
        struct passwd* pw = getpwuid(getuid());
        return std::string(pw->pw_dir);
    }
    
    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\n\r");
        return str.substr(first, (last - first + 1));
    }
    
    std::string extract_json_string(const std::string& json, const std::string& key) {
        std::string search_key = "\"" + key + "\"";
        size_t pos = json.find(search_key);
        if (pos == std::string::npos) return "";
        
        pos = json.find(":", pos);
        if (pos == std::string::npos) return "";
        pos++;
        
        while (pos < json.length() && (json[pos] == ' ' || json[pos] == '\t')) pos++;
        
        if (pos >= json.length() || json[pos] != '"') return "";
        pos++;
        
        size_t end = json.find('"', pos);
        if (end == std::string::npos) return "";
        
        return json.substr(pos, end - pos);
    }
    
    void create_default_config() {
        std::ofstream file(config_file);
        if (!file.is_open()) return;
        
        file << "[\n";
        file << "  {\n";
        file << "    \"name\": \"ファイルマネージャー\",\n";
        file << "    \"command\": \"nemo\",\n";
        file << "    \"icon\": \"folder\"\n";
        file << "  },\n";
        file << "  {\n";
        file << "    \"name\": \"テキストエディタ\",\n";
        file << "    \"command\": \"xed\",\n";
        file << "    \"icon\": \"text-editor\"\n";
        file << "  },\n";
        file << "  {\n";
        file << "    \"name\": \"ターミナル\",\n";
        file << "    \"command\": \"gnome-terminal\",\n";
        file << "    \"icon\": \"utilities-terminal\"\n";
        file << "  },\n";
        file << "  {\n";
        file << "    \"name\": \"ブラウザ\",\n";
        file << "    \"command\": \"firefox\",\n";
        file << "    \"icon\": \"web-browser\"\n";
        file << "  },\n";
        file << "  {\n";
        file << "    \"name\": \"システム設定\",\n";
        file << "    \"command\": \"cinnamon-settings\",\n";
        file << "    \"icon\": \"preferences-system\"\n";
        file << "  }\n";
        file << "]\n";
        file.close();
    }
    
    void load_apps() {
        apps.clear();
        std::ifstream file(config_file);
        if (!file.is_open()) return;
        
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        file.close();
        
        // シンプルなJSONパース（各アプリオブジェクトを抽出）
        size_t pos = 0;
        while ((pos = content.find("{", pos)) != std::string::npos) {
            size_t end = content.find("}", pos);
            if (end == std::string::npos) break;
            
            std::string app_json = content.substr(pos, end - pos + 1);
            
            App app;
            app.name = extract_json_string(app_json, "name");
            app.command = extract_json_string(app_json, "command");
            app.icon = extract_json_string(app_json, "icon");
            
            if (!app.name.empty() && !app.command.empty()) {
                apps.push_back(app);
            }
            
            pos = end + 1;
        }
    }
    
    static void launch_app_cb(GtkMenuItem* item, gpointer data) {
        App* app = static_cast<App*>(data);
        if (!app) return;
        
        std::string cmd = app->command + " &";
        system(cmd.c_str());
    }
    
    static void open_settings_cb(GtkMenuItem* item, gpointer data) {
        DesktopLauncher* launcher = static_cast<DesktopLauncher*>(data);
        if (!launcher) return;
        
        const char* editor = getenv("EDITOR");
        if (!editor) editor = "xed";
        
        std::string cmd = std::string(editor) + " " + launcher->config_file + " &";
        system(cmd.c_str());
    }
    
    static void quit_cb(GtkMenuItem* item, gpointer data) {
        gtk_main_quit();
    }
    
    void create_menu() {
        // 既存のメニューをクリア
        if (menu) {
            gtk_widget_destroy(menu);
        }
        
        menu = gtk_menu_new();
        
        // タイトル
        GtkWidget* title_item = gtk_menu_item_new_with_label("アプリランチャー");
        gtk_widget_set_sensitive(title_item, FALSE);
        gtk_menu_shell_append(GTK_MENU_SHELL(menu), title_item);
        gtk_widget_show(title_item);
        
        // セパレータ
        GtkWidget* separator = gtk_separator_menu_item_new();
        gtk_menu_shell_append(GTK_MENU_SHELL(menu), separator);
        gtk_widget_show(separator);
        
        // アプリメニュー項目
        for (size_t i = 0; i < apps.size(); i++) {
            App* app = &apps[i];
            GtkWidget* menu_item;
            
            if (!app->icon.empty()) {
                GtkWidget* box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
                GtkWidget* icon = gtk_image_new_from_icon_name(app->icon.c_str(), GTK_ICON_SIZE_MENU);
                GtkWidget* label = gtk_label_new(app->name.c_str());
                
                gtk_box_pack_start(GTK_BOX(box), icon, FALSE, FALSE, 0);
                gtk_box_pack_start(GTK_BOX(box), label, FALSE, FALSE, 0);
                
                menu_item = gtk_menu_item_new();
                gtk_container_add(GTK_CONTAINER(menu_item), box);
            } else {
                menu_item = gtk_menu_item_new_with_label(app->name.c_str());
            }
            
            g_signal_connect(menu_item, "activate", G_CALLBACK(launch_app_cb), app);
            gtk_menu_shell_append(GTK_MENU_SHELL(menu), menu_item);
            gtk_widget_show(menu_item);
        }
        
        // セパレータ
        separator = gtk_separator_menu_item_new();
        gtk_menu_shell_append(GTK_MENU_SHELL(menu), separator);
        gtk_widget_show(separator);
        
        // 設定を開く
        GtkWidget* settings_item = gtk_menu_item_new_with_label("設定を開く");
        g_signal_connect(settings_item, "activate", G_CALLBACK(open_settings_cb), this);
        gtk_menu_shell_append(GTK_MENU_SHELL(menu), settings_item);
        gtk_widget_show(settings_item);
        
        // 終了
        GtkWidget* quit_item = gtk_menu_item_new_with_label("終了");
        g_signal_connect(quit_item, "activate", G_CALLBACK(quit_cb), NULL);
        gtk_menu_shell_append(GTK_MENU_SHELL(menu), quit_item);
        gtk_widget_show(quit_item);
    }
    
    static gboolean check_config_update(gpointer data) {
        DesktopLauncher* launcher = static_cast<DesktopLauncher*>(data);
        static time_t last_mtime = 0;
        
        struct stat st;
        if (stat(launcher->config_file.c_str(), &st) == 0) {
            if (st.st_mtime != last_mtime) {
                last_mtime = st.st_mtime;
                launcher->load_apps();
                launcher->create_menu();
                app_indicator_set_menu(launcher->indicator, GTK_MENU(launcher->menu));
            }
        }
        
        return TRUE; // 継続的にチェック
    }
    
public:
    DesktopLauncher() : menu(nullptr) {
        std::string home = get_home_dir();
        std::string config_dir = home + "/.config/desktop-launcher";
        
        // 設定ディレクトリを作成
        mkdir(config_dir.c_str(), 0755);
        
        config_file = config_dir + "/apps.json";
        
        // デフォルト設定を作成（存在しない場合）
        std::ifstream test(config_file);
        if (!test.is_open()) {
            create_default_config();
        }
        test.close();
        
        // アプリ一覧を読み込み
        load_apps();
        
        // トレイアイコンの作成
        // より確実に表示されるアイコン名を試す
        const char* icon_name = "application-x-executable";
        
        // アイコンが存在するか確認し、存在しない場合は別のアイコンを試す
        GtkIconTheme* icon_theme = gtk_icon_theme_get_default();
        if (!gtk_icon_theme_has_icon(icon_theme, icon_name)) {
            // 代替アイコンを試す
            if (gtk_icon_theme_has_icon(icon_theme, "system-run")) {
                icon_name = "system-run";
            } else if (gtk_icon_theme_has_icon(icon_theme, "start-here")) {
                icon_name = "start-here";
            } else if (gtk_icon_theme_has_icon(icon_theme, "applications-system")) {
                icon_name = "applications-system";
            } else {
                icon_name = "gtk-execute";  // 最後のフォールバック
            }
        }
        
        indicator = app_indicator_new(
            "desktop-launcher",
            icon_name,
            APP_INDICATOR_CATEGORY_APPLICATION_STATUS
        );
        
        // アイコンの表示を強制
        app_indicator_set_status(indicator, APP_INDICATOR_STATUS_ACTIVE);
        app_indicator_set_attention_icon_full(indicator, icon_name, "Desktop Launcher");
        
        // メニューの作成
        create_menu();
        app_indicator_set_menu(indicator, GTK_MENU(menu));
        
        // アイコンの表示を確認（デバッグ用）
        g_print("トレイアイコンを作成しました: %s\n", icon_name);
        g_print("アイコンの状態: ACTIVE\n");
        
        // 設定ファイルの監視（2秒ごと）
        g_timeout_add_seconds(2, check_config_update, this);
    }
    
    ~DesktopLauncher() {
        if (menu) {
            gtk_widget_destroy(menu);
        }
    }
    
    // アイコンの状態を取得
    AppIndicatorStatus get_status() {
        return app_indicator_get_status(indicator);
    }
};

int main(int argc, char* argv[]) {
    // GTKの初期化
    gtk_init(&argc, &argv);
    
    // デバッグ情報
    g_print("デスクトップランチャーを起動しています...\n");
    
    DesktopLauncher launcher;
    
    // 少し待ってからアイコンの状態を確認
    g_timeout_add(1000, [](gpointer data) -> gboolean {
        DesktopLauncher* launcher = static_cast<DesktopLauncher*>(data);
        AppIndicatorStatus status = launcher->get_status();
        g_print("アイコンの状態を確認: %d (ACTIVE=1, PASSIVE=0)\n", status);
        if (status != APP_INDICATOR_STATUS_ACTIVE) {
            g_print("警告: アイコンがACTIVE状態ではありません。トレイの設定を確認してください。\n");
        }
        return FALSE;  // 一度だけ実行
    }, &launcher);
    
    gtk_main();
    
    return 0;
}

