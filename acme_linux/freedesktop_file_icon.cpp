#include "platform.h"
#include "freedesktop_file_icon.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <fstream>
#include <limits>
#include <mutex>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>


namespace acme_linux
{

   namespace
   {

      constexpr int kGBusTypeSession = 2;
      constexpr int kGDbusCallFlagsNone = 0;
      constexpr int kGFileQueryInfoNone = 0;
      constexpr int kDbusTimeoutMs = 500;
      constexpr auto kThemeRefreshInterval = std::chrono::seconds(5);

      struct gio_api
      {
         bool initialized = false;
         bool available = false;

         void * handle_gio = nullptr;
         void * handle_gobject = nullptr;
         void * handle_glib = nullptr;

         void (*g_free)(void *) = nullptr;
         void (*g_object_unref)(void *) = nullptr;
         int (*g_type_check_instance_is_a)(void *, unsigned long) = nullptr;
         void (*g_error_free)(void *) = nullptr;

         void * (*g_file_new_for_path)(const char *) = nullptr;
         void * (*g_file_query_info)(void *, const char *, int, void *, void **) = nullptr;
         void * (*g_file_info_get_icon)(void *) = nullptr;
         char * (*g_file_get_path)(void *) = nullptr;

         char * (*g_content_type_guess)(const char *, const unsigned char *, size_t, int *) = nullptr;
         void * (*g_content_type_get_icon)(const char *) = nullptr;

         unsigned long (*g_file_icon_get_type)() = nullptr;
         void * (*g_file_icon_get_file)(void *) = nullptr;

         unsigned long (*g_themed_icon_get_type)() = nullptr;
         const char * const * (*g_themed_icon_get_names)(void *) = nullptr;

         unsigned long (*g_emblemed_icon_get_type)() = nullptr;
         void * (*g_emblemed_icon_get_icon)(void *) = nullptr;

         void * (*g_settings_schema_source_get_default)() = nullptr;
         void * (*g_settings_schema_source_lookup)(void *, const char *, int) = nullptr;
         int (*g_settings_schema_has_key)(void *, const char *) = nullptr;
         void (*g_settings_schema_unref)(void *) = nullptr;
         void * (*g_settings_new)(const char *) = nullptr;
         char * (*g_settings_get_string)(void *, const char *) = nullptr;

         void * (*g_bus_get_sync)(int, void *, void **) = nullptr;
         void * (*g_dbus_connection_call_sync)(
            void *, const char *, const char *, const char *, const char *,
            void *, const void *, int, int, void *, void **) = nullptr;
         void * (*g_variant_new)(const char *, ...) = nullptr;
         void * (*g_variant_get_child_value)(void *, size_t) = nullptr;
         void * (*g_variant_get_variant)(void *) = nullptr;
         const char * (*g_variant_get_type_string)(void *) = nullptr;
         const char * (*g_variant_get_string)(void *, size_t *) = nullptr;
         void (*g_variant_unref)(void *) = nullptr;

         template < typename Fn >
         void load_sym(Fn & fn, const char * name)
         {
            void * sym = nullptr;
            if (handle_gio)
            {
               sym = dlsym(handle_gio, name);
            }
            if (!sym && handle_gobject)
            {
               sym = dlsym(handle_gobject, name);
            }
            if (!sym && handle_glib)
            {
               sym = dlsym(handle_glib, name);
            }
            fn = reinterpret_cast<Fn>(sym);
         }

         void ensure_loaded()
         {
            if (initialized)
            {
               return;
            }
            initialized = true;

            handle_gio = dlopen("libgio-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);
            if (!handle_gio)
            {
               handle_gio = dlopen("libgio-2.0.so", RTLD_LAZY | RTLD_LOCAL);
            }
            handle_gobject = dlopen("libgobject-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);
            handle_glib = dlopen("libglib-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);

            if (!handle_gio)
            {
               return;
            }

            load_sym(g_free, "g_free");
            load_sym(g_object_unref, "g_object_unref");
            load_sym(g_type_check_instance_is_a, "g_type_check_instance_is_a");
            load_sym(g_error_free, "g_error_free");

            load_sym(g_file_new_for_path, "g_file_new_for_path");
            load_sym(g_file_query_info, "g_file_query_info");
            load_sym(g_file_info_get_icon, "g_file_info_get_icon");
            load_sym(g_file_get_path, "g_file_get_path");

            load_sym(g_content_type_guess, "g_content_type_guess");
            load_sym(g_content_type_get_icon, "g_content_type_get_icon");

            load_sym(g_file_icon_get_type, "g_file_icon_get_type");
            load_sym(g_file_icon_get_file, "g_file_icon_get_file");

            load_sym(g_themed_icon_get_type, "g_themed_icon_get_type");
            load_sym(g_themed_icon_get_names, "g_themed_icon_get_names");

            load_sym(g_emblemed_icon_get_type, "g_emblemed_icon_get_type");
            load_sym(g_emblemed_icon_get_icon, "g_emblemed_icon_get_icon");

            load_sym(g_settings_schema_source_get_default, "g_settings_schema_source_get_default");
            load_sym(g_settings_schema_source_lookup, "g_settings_schema_source_lookup");
            load_sym(g_settings_schema_has_key, "g_settings_schema_has_key");
            load_sym(g_settings_schema_unref, "g_settings_schema_unref");
            load_sym(g_settings_new, "g_settings_new");
            load_sym(g_settings_get_string, "g_settings_get_string");

            load_sym(g_bus_get_sync, "g_bus_get_sync");
            load_sym(g_dbus_connection_call_sync, "g_dbus_connection_call_sync");
            load_sym(g_variant_new, "g_variant_new");
            load_sym(g_variant_get_child_value, "g_variant_get_child_value");
            load_sym(g_variant_get_variant, "g_variant_get_variant");
            load_sym(g_variant_get_type_string, "g_variant_get_type_string");
            load_sym(g_variant_get_string, "g_variant_get_string");
            load_sym(g_variant_unref, "g_variant_unref");

            available = g_free && g_object_unref && g_type_check_instance_is_a
               && g_file_new_for_path && g_file_query_info && g_file_info_get_icon
               && g_file_get_path && g_themed_icon_get_type && g_themed_icon_get_names;
         }
      };

      std::string trim(const std::string & s)
      {
         size_t start = 0;
         while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
         {
            ++start;
         }
         size_t end = s.size();
         while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
         {
            --end;
         }
         return s.substr(start, end - start);
      }

      std::string to_lower(std::string s)
      {
         for (char & c : s)
         {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
         }
         return s;
      }

      std::string strip_quotes(std::string s)
      {
         s = trim(s);
         if (s.size() >= 2 && ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\'')))
         {
            return s.substr(1, s.size() - 2);
         }
         return s;
      }

      std::vector<std::string> split(const std::string & s, char delim)
      {
         std::vector<std::string> out;
         std::stringstream ss(s);
         std::string item;
         while (std::getline(ss, item, delim))
         {
            std::string t = trim(item);
            if (!t.empty())
            {
               out.push_back(std::move(t));
            }
         }
         return out;
      }

      std::string env_string(const char * name)
      {
         const char * val = std::getenv(name);
         return val ? std::string(val) : std::string();
      }

      bool file_readable(const std::string & path)
      {
         struct stat st {};
         return !path.empty() && ::stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode)
            && ::access(path.c_str(), R_OK) == 0;
      }

      bool dir_exists(const std::string & path)
      {
         struct stat st {};
         return !path.empty() && ::stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
      }

      std::string xdg_config_home()
      {
         std::string dir = env_string("XDG_CONFIG_HOME");
         if (!dir.empty())
         {
            return dir;
         }
         std::string home = env_string("HOME");
         return home.empty() ? std::string() : (home + "/.config");
      }

      std::vector<std::string> xdg_config_dirs()
      {
         std::vector<std::string> dirs;
         std::string home = xdg_config_home();
         if (!home.empty())
         {
            dirs.push_back(home);
         }
         std::string sys = env_string("XDG_CONFIG_DIRS");
         if (sys.empty())
         {
            sys = "/etc/xdg";
         }
         for (const auto & d : split(sys, ':'))
         {
            dirs.push_back(d);
         }
         return dirs;
      }

      std::vector<std::string> icon_base_dirs()
      {
         std::vector<std::string> dirs;
         auto add_unique = [&](std::string p)
         {
            while (p.size() > 1 && p.back() == '/')
            {
               p.pop_back();
            }
            if (dir_exists(p) && std::find(dirs.begin(), dirs.end(), p) == dirs.end())
            {
               dirs.push_back(std::move(p));
            }
         };

         std::string home = env_string("HOME");
         if (!home.empty())
         {
            add_unique(home + "/.icons");
         }

         std::string data_home = env_string("XDG_DATA_HOME");
         if (data_home.empty() && !home.empty())
         {
            data_home = home + "/.local/share";
         }
         if (!data_home.empty())
         {
            while (data_home.size() > 1 && data_home.back() == '/') data_home.pop_back();
            add_unique(data_home + "/icons");
         }

         std::string data_dirs = env_string("XDG_DATA_DIRS");
         if (data_dirs.empty())
         {
            data_dirs = "/usr/local/share:/usr/share";
         }
         for (auto d : split(data_dirs, ':'))
         {
            while (d.size() > 1 && d.back() == '/') d.pop_back();
            add_unique(d + "/icons");
         }
         add_unique("/usr/share/icons");

         return dirs;
      }

      std::string read_ini_value(const std::string & path, const std::string & section, const std::string & key)
      {
         std::ifstream in(path);
         if (!in)
         {
            return {};
         }
         std::string current_section;
         std::string target_section = to_lower(section);
         std::string target_key = to_lower(key);
         std::string line;
         while (std::getline(in, line))
         {
            std::string t = trim(line);
            if (t.empty() || t[0] == '#' || t[0] == ';')
            {
               continue;
            }
            if (t.front() == '[' && t.back() == ']')
            {
               current_section = to_lower(trim(t.substr(1, t.size() - 2)));
               continue;
            }
            if (!target_section.empty() && current_section != target_section)
            {
               continue;
            }
            auto eq = t.find('=');
            if (eq == std::string::npos)
            {
               continue;
            }
            if (to_lower(trim(t.substr(0, eq))) == target_key)
            {
               return strip_quotes(t.substr(eq + 1));
            }
         }
         return {};
      }

      std::string read_gtkrc2_icon_theme(const std::string & path)
      {
         std::ifstream in(path);
         if (!in)
         {
            return {};
         }
         std::string line;
         while (std::getline(in, line))
         {
            std::string t = trim(line);
            if (t.empty() || t[0] == '#')
            {
               continue;
            }
            auto eq = t.find('=');
            if (eq == std::string::npos)
            {
               continue;
            }
            if (to_lower(trim(t.substr(0, eq))) == "gtk-icon-theme-name")
            {
               return strip_quotes(t.substr(eq + 1));
            }
         }
         return {};
      }

      std::string read_xfce_xml_icon_theme(const std::string & path)
      {
         std::ifstream in(path);
         if (!in)
         {
            return {};
         }
         std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
         const std::string marker = "name=\"IconThemeName\"";
         auto pos = content.find(marker);
         if (pos == std::string::npos)
         {
            return {};
         }
         auto end_tag = content.find('>', pos);
         if (end_tag == std::string::npos)
         {
            return {};
         }
         auto val_pos = content.find("value=\"", pos);
         if (val_pos == std::string::npos || val_pos > end_tag)
         {
            return {};
         }
         val_pos += 7;
         auto val_end = content.find('"', val_pos);
         if (val_end == std::string::npos || val_end > end_tag)
         {
            return {};
         }
         return trim(content.substr(val_pos, val_end - val_pos));
      }

      std::string query_gsettings_string(gio_api & gio, const char * schema_id, const char * key)
      {
         if (!gio.available || !gio.g_settings_schema_source_get_default
             || !gio.g_settings_schema_source_lookup || !gio.g_settings_schema_has_key
             || !gio.g_settings_schema_unref || !gio.g_settings_new || !gio.g_settings_get_string)
         {
            return {};
         }
         void * source = gio.g_settings_schema_source_get_default();
         if (!source)
         {
            return {};
         }
         void * schema = gio.g_settings_schema_source_lookup(source, schema_id, 1);
         if (!schema)
         {
            return {};
         }
         bool has_key = gio.g_settings_schema_has_key(schema, key) != 0;
         gio.g_settings_schema_unref(schema);
         if (!has_key)
         {
            return {};
         }
         void * settings = gio.g_settings_new(schema_id);
         if (!settings)
         {
            return {};
         }
         char * val = gio.g_settings_get_string(settings, key);
         std::string result = val ? trim(val) : std::string();
         if (val)
         {
            gio.g_free(val);
         }
         gio.g_object_unref(settings);
         return result;
      }

      std::string unwrap_dbus_string_reply(gio_api & gio, void * reply)
      {
         if (!reply || !gio.g_variant_get_child_value || !gio.g_variant_get_variant
             || !gio.g_variant_get_type_string || !gio.g_variant_get_string || !gio.g_variant_unref)
         {
            return {};
         }
         std::string result;
         void * current = gio.g_variant_get_child_value(reply, 0);
         for (int depth = 0; current && depth < 4; ++depth)
         {
            const char * type_str = gio.g_variant_get_type_string(current);
            if (!type_str)
            {
               break;
            }
            if (std::strcmp(type_str, "s") == 0)
            {
               const char * s = gio.g_variant_get_string(current, nullptr);
               if (s)
               {
                  result = trim(s);
               }
               break;
            }
            if (std::strcmp(type_str, "v") == 0)
            {
               void * inner = gio.g_variant_get_variant(current);
               gio.g_variant_unref(current);
               current = inner;
               continue;
            }
            break;
         }
         if (current)
         {
            gio.g_variant_unref(current);
         }
         return result;
      }

      std::string query_dbus_string(
         gio_api & gio,
         const char * bus_name,
         const char * object_path,
         const char * interface_name,
         const char * method_name,
         const char * arg1,
         const char * arg2)
      {
         if (!gio.available || !gio.g_bus_get_sync || !gio.g_dbus_connection_call_sync
             || !gio.g_variant_new || !gio.g_variant_unref)
         {
            return {};
         }
         void * err = nullptr;
         void * bus = gio.g_bus_get_sync(kGBusTypeSession, nullptr, &err);
         if (err && gio.g_error_free)
         {
            gio.g_error_free(err);
            err = nullptr;
         }
         if (!bus)
         {
            return {};
         }
         void * params = gio.g_variant_new("(ss)", arg1, arg2);
         void * reply = gio.g_dbus_connection_call_sync(
            bus, bus_name, object_path, interface_name, method_name,
            params, nullptr, kGDbusCallFlagsNone, kDbusTimeoutMs, nullptr, &err);
         if (err && gio.g_error_free)
         {
            gio.g_error_free(err);
            err = nullptr;
         }
         std::string result;
         if (reply)
         {
            result = unwrap_dbus_string_reply(gio, reply);
            gio.g_variant_unref(reply);
         }
         gio.g_object_unref(bus);
         return result;
      }

      std::string detect_xfce_icon_theme(gio_api & gio)
      {
         std::string theme = query_dbus_string(
            gio, "org.xfce.Xfconf", "/org/xfce/Xfconf", "org.xfce.Xfconf",
            "GetProperty", "xsettings", "/Net/IconThemeName");
         if (!theme.empty())
         {
            return theme;
         }
         for (const auto & dir : xdg_config_dirs())
         {
            theme = read_xfce_xml_icon_theme(dir + "/xfce4/xfconf/xfce-perchannel-xml/xsettings.xml");
            if (!theme.empty())
            {
               return theme;
            }
         }
         return {};
      }

      std::string detect_kde_icon_theme()
      {
         for (const auto & dir : xdg_config_dirs())
         {
            std::string theme = read_ini_value(dir + "/kdeglobals", "Icons", "Theme");
            if (!theme.empty())
            {
               return theme;
            }
         }
         return {};
      }

      std::string detect_lxqt_icon_theme()
      {
         for (const auto & dir : xdg_config_dirs())
         {
            std::string theme = read_ini_value(dir + "/lxqt/lxqt.conf", "General", "icon_theme");
            if (!theme.empty())
            {
               return theme;
            }
         }
         return {};
      }

      std::string detect_gtk_ini_icon_theme()
      {
         for (const auto & dir : xdg_config_dirs())
         {
            std::string theme = read_ini_value(dir + "/gtk-4.0/settings.ini", "Settings", "gtk-icon-theme-name");
            if (!theme.empty())
            {
               return theme;
            }
            theme = read_ini_value(dir + "/gtk-3.0/settings.ini", "Settings", "gtk-icon-theme-name");
            if (!theme.empty())
            {
               return theme;
            }
         }
         std::string home = env_string("HOME");
         if (!home.empty())
         {
            std::string theme = read_gtkrc2_icon_theme(home + "/.gtkrc-2.0");
            if (!theme.empty())
            {
               return theme;
            }
         }
         std::string etc_theme = read_ini_value("/etc/gtk-3.0/settings.ini", "Settings", "gtk-icon-theme-name");
         if (!etc_theme.empty())
         {
            return etc_theme;
         }
         return {};
      }

      std::string detect_gnome_icon_theme(gio_api & gio)
      {
         std::string theme = query_gsettings_string(gio, "org.gnome.desktop.interface", "icon-theme");
         if (!theme.empty())
         {
            return theme;
         }
         theme = query_dbus_string(
            gio, "org.freedesktop.portal.Desktop", "/org/freedesktop/portal/desktop",
            "org.freedesktop.portal.Settings", "Read",
            "org.gnome.desktop.interface", "icon-theme");
         if (!theme.empty())
         {
            return theme;
         }
         return {};
      }

      std::string detect_active_icon_theme(gio_api & gio)
      {
         std::string desktop = to_lower(env_string("XDG_CURRENT_DESKTOP") + ":" + env_string("DESKTOP_SESSION"));
         std::string theme;

         if (desktop.find("xfce") != std::string::npos)
         {
            theme = detect_xfce_icon_theme(gio);
            if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         }
         else if (desktop.find("kde") != std::string::npos || desktop.find("plasma") != std::string::npos)
         {
            theme = detect_kde_icon_theme();
            if (theme.empty()) theme = "breeze";
         }
         else if (desktop.find("lxqt") != std::string::npos)
         {
            theme = detect_lxqt_icon_theme();
            if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         }
         else if (desktop.find("mate") != std::string::npos)
         {
            theme = query_gsettings_string(gio, "org.mate.interface", "icon-theme");
            if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         }
         else if (desktop.find("cinnamon") != std::string::npos)
         {
            theme = query_gsettings_string(gio, "org.cinnamon.desktop.interface", "icon-theme");
            if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         }
         else if (desktop.find("gnome") != std::string::npos
                  || desktop.find("ubuntu") != std::string::npos
                  || desktop.find("budgie") != std::string::npos
                  || desktop.find("pantheon") != std::string::npos
                  || desktop.find("unity") != std::string::npos)
         {
            theme = detect_gnome_icon_theme(gio);
            if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         }

         if (theme.empty()) theme = detect_gtk_ini_icon_theme();
         if (theme.empty()) theme = detect_gnome_icon_theme(gio);
         if (theme.empty()) theme = detect_xfce_icon_theme(gio);
         if (theme.empty()) theme = detect_kde_icon_theme();
         if (theme.empty()) theme = detect_lxqt_icon_theme();
         if (theme.empty()) theme = "Adwaita";

         return theme;
      }

      enum class dir_type
      {
         fixed,
         scalable,
         threshold
      };

      struct theme_subdir
      {
         std::string subdir;
         int size = 0;
         int scale = 1;
         int min_size = 0;
         int max_size = 0;
         int threshold = 2;
         dir_type type = dir_type::threshold;

         int distance(int desired) const
         {
            if (type == dir_type::fixed)
            {
               return std::abs(size - desired);
            }
            if (type == dir_type::scalable)
            {
               if (desired < min_size) return min_size - desired;
               if (desired > max_size) return desired - max_size;
               return 0;
            }
            // Threshold
            if (desired < size - threshold) return (size - threshold) - desired;
            if (desired > size + threshold) return desired - (size + threshold);
            return 0;
         }
      };

      struct icon_theme_data
      {
         std::string name;
         std::vector<std::string> theme_roots;
         std::vector<std::string> inherits;
         std::vector<theme_subdir> subdirs;
      };

      icon_theme_data parse_icon_theme(const std::string & theme_name, const std::vector<std::string> & base_dirs)
      {
         icon_theme_data data;
         data.name = theme_name;

         std::string index_path;
         for (const auto & base : base_dirs)
         {
            std::string root = base + "/" + theme_name;
            if (dir_exists(root))
            {
               data.theme_roots.push_back(root);
               if (index_path.empty() && file_readable(root + "/index.theme"))
               {
                  index_path = root + "/index.theme";
               }
            }
         }

         if (index_path.empty())
         {
            return data;
         }

         std::ifstream in(index_path);
         if (!in)
         {
            return data;
         }

         std::vector<std::string> dir_names;
         std::unordered_map<std::string, theme_subdir> subdir_map;
         std::string section;
         std::string line;

         while (std::getline(in, line))
         {
            std::string t = trim(line);
            if (t.empty() || t[0] == '#' || t[0] == ';')
            {
               continue;
            }
            if (t.front() == '[' && t.back() == ']')
            {
               section = trim(t.substr(1, t.size() - 2));
               continue;
            }
            auto eq = t.find('=');
            if (eq == std::string::npos)
            {
               continue;
            }
            std::string k = trim(t.substr(0, eq));
            std::string v = trim(t.substr(eq + 1));

            if (section == "Icon Theme")
            {
               if (k == "Inherits")
               {
                  data.inherits = split(v, ',');
               }
               else if (k == "Directories" || k == "ScaledDirectories")
               {
                  for (const auto & d : split(v, ','))
                  {
                     if (std::find(dir_names.begin(), dir_names.end(), d) == dir_names.end())
                     {
                        dir_names.push_back(d);
                     }
                  }
               }
            }
            else if (!section.empty())
            {
               auto & sd = subdir_map[section];
               sd.subdir = section;
               if (k == "Size")
               {
                  sd.size = std::atoi(v.c_str());
               }
               else if (k == "Scale")
               {
                  int sc = std::atoi(v.c_str());
                  if (sc > 0) sd.scale = sc;
               }
               else if (k == "MinSize")
               {
                  sd.min_size = std::atoi(v.c_str());
               }
               else if (k == "MaxSize")
               {
                  sd.max_size = std::atoi(v.c_str());
               }
               else if (k == "Threshold")
               {
                  sd.threshold = std::atoi(v.c_str());
               }
               else if (k == "Type")
               {
                  std::string lv = to_lower(v);
                  if (lv == "fixed") sd.type = dir_type::fixed;
                  else if (lv == "scalable") sd.type = dir_type::scalable;
                  else sd.type = dir_type::threshold;
               }
            }
         }

         for (const auto & d : dir_names)
         {
            auto it = subdir_map.find(d);
            if (it == subdir_map.end() || it->second.size <= 0)
            {
               continue;
            }
            theme_subdir sd = it->second;
            if (sd.min_size <= 0) sd.min_size = sd.size;
            if (sd.max_size <= 0) sd.max_size = sd.size;
            data.subdirs.push_back(std::move(sd));
         }

         return data;
      }

      struct freedesktop_icon_resolver
      {
         std::mutex mutex;
         gio_api gio;
         std::vector<std::string> base_dirs;
         std::string active_theme;
         std::chrono::steady_clock::time_point theme_checked_at{};
         std::unordered_map<std::string, icon_theme_data> themes;
         std::unordered_map<std::string, std::string> lookup_cache;

         const icon_theme_data & get_theme(const std::string & name)
         {
            auto it = themes.find(name);
            if (it != themes.end())
            {
               return it->second;
            }
            auto inserted = themes.emplace(name, parse_icon_theme(name, base_dirs));
            return inserted.first->second;
         }

         void build_theme_chain(const std::string & root_theme, std::vector<std::string> & out)
         {
            std::unordered_set<std::string> visited;
            std::vector<std::string> queue;
            queue.push_back(root_theme);

            for (size_t i = 0; i < queue.size(); ++i)
            {
               const std::string name = queue[i];
               if (name.empty() || !visited.insert(name).second)
               {
                  continue;
               }
               out.push_back(name);
               const auto & td = get_theme(name);
               for (const auto & parent : td.inherits)
               {
                  if (!visited.count(parent))
                  {
                     queue.push_back(parent);
                  }
               }
            }

            if (visited.insert("hicolor").second)
            {
               out.push_back("hicolor");
            }
         }

         std::string find_in_theme(const icon_theme_data & theme, const std::string & icon_name, int desired_size)
         {
            if (theme.theme_roots.empty() || theme.subdirs.empty())
            {
               return {};
            }

            static constexpr const char * kExtensions[] = { ".png", ".svg", ".xpm" };

            std::string best_path;
            int best_dist = std::numeric_limits<int>::max();
            int best_scale_penalty = std::numeric_limits<int>::max();
            int best_type_penalty = std::numeric_limits<int>::max();
            int best_ext_penalty = std::numeric_limits<int>::max();

            for (const auto & sd : theme.subdirs)
            {
               int scale_penalty = (sd.scale == 1) ? 0 : 1;
               int dist = sd.distance(desired_size);
               int type_penalty = (sd.type == dir_type::scalable) ? 1 : 0;

               if (scale_penalty > best_scale_penalty) continue;
               if (scale_penalty == best_scale_penalty && dist > best_dist) continue;
               if (scale_penalty == best_scale_penalty && dist == best_dist
                   && type_penalty > best_type_penalty) continue;

               for (const auto & root : theme.theme_roots)
               {
                  std::string dir_prefix = root + "/" + sd.subdir + "/" + icon_name;
                  for (int ext_idx = 0; ext_idx < 3; ++ext_idx)
                  {
                     if (scale_penalty == best_scale_penalty && dist == best_dist
                         && type_penalty == best_type_penalty && ext_idx >= best_ext_penalty)
                     {
                        break;
                     }
                     std::string candidate = dir_prefix + kExtensions[ext_idx];
                     if (file_readable(candidate))
                     {
                        best_path = std::move(candidate);
                        best_scale_penalty = scale_penalty;
                        best_dist = dist;
                        best_type_penalty = type_penalty;
                        best_ext_penalty = ext_idx;
                        break;
                     }
                  }
               }

               if (best_scale_penalty == 0 && best_dist == 0 && best_type_penalty == 0 && best_ext_penalty == 0)
               {
                  break;
               }
            }

            return best_path;
         }

         std::string resolve_icon_names(const std::vector<std::string> & names, int desired_size)
         {
            if (names.empty())
            {
               return {};
            }

            std::string cache_key = active_theme + "|" + std::to_string(desired_size);
            for (const auto & n : names)
            {
               cache_key += "|" + n;
            }
            auto cit = lookup_cache.find(cache_key);
            if (cit != lookup_cache.end())
            {
               return cit->second;
            }

            std::vector<std::string> chain;
            build_theme_chain(active_theme, chain);

            std::string found;
            for (const auto & theme_name : chain)
            {
               const auto & td = get_theme(theme_name);
               for (const auto & icon_name : names)
               {
                  found = find_in_theme(td, icon_name, desired_size);
                  if (!found.empty())
                  {
                     break;
                  }
               }
               if (!found.empty())
               {
                  break;
               }
            }

            if (found.empty())
            {
               static constexpr const char * kExtensions[] = { ".png", ".svg", ".xpm" };
               for (const auto & icon_name : names)
               {
                  for (const char * ext : kExtensions)
                  {
                     std::string candidate = "/usr/share/pixmaps/" + icon_name + ext;
                     if (file_readable(candidate))
                     {
                        found = std::move(candidate);
                        break;
                     }
                  }
                  if (!found.empty())
                  {
                     break;
                  }
               }
            }

            lookup_cache.emplace(std::move(cache_key), found);
            return found;
         }

         void extract_gio_icon_candidates(
            const std::string & path,
            std::string & direct_file_path,
            std::vector<std::string> & icon_names)
         {
            if (!gio.available)
            {
               return;
            }

            void * gfile = gio.g_file_new_for_path(path.c_str());
            if (!gfile)
            {
               return;
            }

            void * info = gio.g_file_query_info(gfile, "standard::icon", kGFileQueryInfoNone, nullptr, nullptr);
            void * gicon = info ? gio.g_file_info_get_icon(info) : nullptr;
            void * fallback_icon = nullptr;

            if (!gicon && gio.g_content_type_guess && gio.g_content_type_get_icon)
            {
               char * content_type = gio.g_content_type_guess(path.c_str(), nullptr, 0, nullptr);
               if (content_type)
               {
                  fallback_icon = gio.g_content_type_get_icon(content_type);
                  gio.g_free(content_type);
                  gicon = fallback_icon;
               }
            }

            if (gicon && gio.g_emblemed_icon_get_type && gio.g_emblemed_icon_get_icon
                && gio.g_type_check_instance_is_a(gicon, gio.g_emblemed_icon_get_type()))
            {
               void * base_icon = gio.g_emblemed_icon_get_icon(gicon);
               if (base_icon)
               {
                  gicon = base_icon;
               }
            }

            if (gicon && gio.g_file_icon_get_type && gio.g_file_icon_get_file
                && gio.g_type_check_instance_is_a(gicon, gio.g_file_icon_get_type()))
            {
               void * icon_file = gio.g_file_icon_get_file(gicon);
               if (icon_file)
               {
                  char * icon_path = gio.g_file_get_path(icon_file);
                  if (icon_path)
                  {
                     if (file_readable(icon_path))
                     {
                        direct_file_path = icon_path;
                     }
                     gio.g_free(icon_path);
                  }
               }
            }
            else if (gicon && gio.g_type_check_instance_is_a(gicon, gio.g_themed_icon_get_type()))
            {
               const char * const * names = gio.g_themed_icon_get_names(gicon);
               if (names)
               {
                  for (size_t i = 0; names[i] != nullptr; ++i)
                  {
                     if (names[i][0] != '\0')
                     {
                        icon_names.emplace_back(names[i]);
                     }
                  }
               }
            }

            if (fallback_icon)
            {
               gio.g_object_unref(fallback_icon);
            }
            if (info)
            {
               gio.g_object_unref(info);
            }
            gio.g_object_unref(gfile);
         }

         std::string lookup(const std::string & path, int desired_size)
         {
            if (path.empty())
            {
               return {};
            }
            if (desired_size <= 0)
            {
               desired_size = 48;
            }

            std::lock_guard<std::mutex> lock(mutex);
            gio.ensure_loaded();

            if (base_dirs.empty())
            {
               base_dirs = icon_base_dirs();
            }

            auto now = std::chrono::steady_clock::now();
            if (active_theme.empty() || (now - theme_checked_at) >= kThemeRefreshInterval)
            {
               std::string detected = detect_active_icon_theme(gio);
               if (detected != active_theme)
               {
                  active_theme = std::move(detected);
                  lookup_cache.clear();
               }
               theme_checked_at = now;
            }

            std::string direct_file_path;
            std::vector<std::string> icon_names;
            extract_gio_icon_candidates(path, direct_file_path, icon_names);

            if (!direct_file_path.empty())
            {
               return direct_file_path;
            }

            if (icon_names.empty())
            {
               if (dir_exists(path))
               {
                  icon_names.push_back("folder");
                  icon_names.push_back("inode-directory");
               }
               else
               {
                  icon_names.push_back("text-x-generic");
                  icon_names.push_back("application-x-generic");
               }
            }

            return resolve_icon_names(icon_names, desired_size);
         }
      };

      freedesktop_icon_resolver & resolver()
      {
         static freedesktop_icon_resolver instance;
         return instance;
      }

   } // namespace


   ::string freedesktop_file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize)
   {
      if (scopedstrPath.is_empty())
      {
         return {};
      }
      std::string path(scopedstrPath.begin(), scopedstrPath.size());
      std::string icon = resolver().lookup(path, iSize);
      return icon.empty() ? ::string() : ::string(icon.c_str(), icon.size());
   }


} // namespace acme_linux
