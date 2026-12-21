// Silkit —— 跨库数据库工作台（MySQL / PostgreSQL / SQLite）
//
// M1：SQLite 连接 → 对象树 → 查询 → 流式结果的端到端工作台。
// UI 全部在前端；C++ 负责窗口、异步任务路由、数据库会话、配置与日志。
#include "app/version.h"
#include "core/logger.h"
#include "core/paths.h"
#include "core/profiles.h"
#include "core/settings.h"
#include "db/session_manager.h"
#include "ipc/async_router.h"
#include "ipc/commands.h"

#include <tauricpp/app.hpp>

#include <Windows.h>

#include <cstdio>
#include <string>

namespace {

/// 窗口标题（同时用于第二次启动时定位已有窗口）。
constexpr wchar_t kWindowTitleW[] = L"Silkit — 跨库数据库工作台";
constexpr const char* kWindowTitleUtf8 = "Silkit — 跨库数据库工作台";

/// app_icon.rc 中的图标资源 ID（IDI_ICON1）。
constexpr int kAppIconId = 1;

COLORREF ParseHexColor(const std::string& hex, COLORREF fallback) {
    if (hex.size() != 7 || hex[0] != '#') return fallback;
    auto channel = [&hex](size_t offset) -> BYTE {
        return static_cast<BYTE>(std::stoi(hex.substr(offset, 2), nullptr, 16));
    };
    return RGB(channel(1), channel(3), channel(5));
}

/// 第二次启动时激活已有窗口（标题即窗口标识）。
void ActivateExistingInstance() {
    if (HWND existing = FindWindowW(nullptr, kWindowTitleW)) {
        if (IsIconic(existing)) {
            ShowWindow(existing, SW_RESTORE);
        }
        SetForegroundWindow(existing);
        FLASHWINFO info{};
        info.cbSize = sizeof(info);
        info.hwnd = existing;
        info.dwFlags = FLASHW_TRAY;
        info.uCount = 2;
        FlashWindowEx(&info);
    }
}

/// 未处理异常时写一份本地崩溃日志（不包含连接密码等敏感信息）。
LONG WINAPI CrashLogFilter(EXCEPTION_POINTERS* pointers) {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    wchar_t name[64]{};
    swprintf_s(name, L"crash-%04u%02u%02u-%02u%02u%02u.log", st.wYear, st.wMonth, st.wDay,
               st.wHour, st.wMinute, st.wSecond);
    const auto path = silkit::Paths::LogsDir() / name;

    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        const DWORD code = (pointers && pointers->ExceptionRecord)
                               ? pointers->ExceptionRecord->ExceptionCode
                               : 0;
        const void* address = (pointers && pointers->ExceptionRecord)
                                  ? pointers->ExceptionRecord->ExceptionAddress
                                  : nullptr;
        char buffer[768]{};
        const int length = std::snprintf(
            buffer, sizeof(buffer),
            "Silkit %s crash\n"
            "time=%04u-%02u-%02u %02u:%02u:%02u\n"
            "exception=0x%08lX\n"
            "address=%p\n"
            "thread=%lu\n",
            silkit::kVersion, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
            static_cast<unsigned long>(code), address,
            static_cast<unsigned long>(GetCurrentThreadId()));
        if (length > 0) {
            DWORD written = 0;
            WriteFile(file, buffer, static_cast<DWORD>(length), &written, nullptr);
        }
        CloseHandle(file);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

}  // namespace

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    HANDLE instance_mutex = CreateMutexW(nullptr, FALSE, L"Local\\Silkit.SingleInstance");
    if (instance_mutex != nullptr && GetLastError() == ERROR_ALREADY_EXISTS) {
        ActivateExistingInstance();
        CloseHandle(instance_mutex);
        return 0;
    }

    if (!silkit::Paths::Initialize()) {
        MessageBoxW(nullptr, L"无法创建数据目录 %APPDATA%\\Silkit，请检查权限。", L"Silkit",
                    MB_OK | MB_ICONERROR);
        if (instance_mutex) CloseHandle(instance_mutex);
        return 1;
    }

    silkit::Logger::Instance().Init(silkit::Paths::LogsDir());
    SetUnhandledExceptionFilter(CrashLogFilter);
    silkit::LogInfo(std::string("Silkit ") + silkit::kVersion + " 启动");

    silkit::Settings settings;
    settings.Load(silkit::Paths::SettingsFile());

    silkit::ProfileStore profiles(silkit::Paths::ProfilesFile());
    profiles.Load();
    silkit::session::SessionManager sessions;

    const auto snapshot = settings.Snapshot();
    const std::string theme = snapshot["ui"].value("theme", std::string{"bloom"});
    const std::string bg_hex = silkit::ipc::ThemeBackground(theme);

    tauricpp::App::Config config;
    config.window_config.title = kWindowTitleUtf8;
    config.window_config.width = 1120;
    config.window_config.height = 700;
    config.window_config.center = true;
    config.window_config.resizable = true;
    config.window_config.decorations = false;  // 使用 TauriCPP 1.2.0 的无框标题栏
    config.window_config.devtools = true;
    config.window_config.bg_color = ParseHexColor(bg_hex, RGB(255, 247, 249));

    tauricpp::App app(config);
    silkit::ipc::AsyncRouter router(app.GetBridge(), 4);

    // 窗口在 App::Run() 内部创建，因此命令注册必须放进 OnSetup。
    // 窗口类背景与 WebView2 DefaultBackgroundColor 已在 Window::CreateNativeWindow /
    // SetWebViewBackgroundColor 中按 config.bg_color 设置，启动阶段不会闪白。
    app.OnSetup([&router, &settings, &profiles, &sessions](tauricpp::App& instance) {
        // 标题栏/任务栏图标取自 exe 内嵌的 app_icon.ico（大小两种尺寸）。
        HMODULE module = GetModuleHandleW(nullptr);
        HWND hwnd = instance.GetWindow().GetHwnd();
        HICON icon_big = static_cast<HICON>(LoadImageW(module, MAKEINTRESOURCEW(kAppIconId), IMAGE_ICON,
                                                       GetSystemMetrics(SM_CXICON),
                                                       GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR));
        HICON icon_small = static_cast<HICON>(LoadImageW(module, MAKEINTRESOURCEW(kAppIconId), IMAGE_ICON,
                                                         GetSystemMetrics(SM_CXSMICON),
                                                         GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
        if (icon_big) SendMessageW(hwnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon_big));
        if (icon_small) SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon_small));

        // 无框标题栏的窗口操作必须直接在 Bridge（UI 线程）注册；
        // AsyncRouter 的 handler 会在 worker 线程执行，StartDrag/StartResize 不能在 worker 调用。
        auto& window = instance.GetWindow();
        auto& bridge = instance.GetBridge();
        bridge.RegisterCommand("window.minimize", [&window](const nlohmann::json&) -> nlohmann::json {
            window.Minimize();
            return {{"success", true}};
        });
        bridge.RegisterCommand("window.maximize", [&window](const nlohmann::json&) -> nlohmann::json {
            window.Maximize();
            return {{"success", true}};
        });
        bridge.RegisterCommand("window.restore", [&window](const nlohmann::json&) -> nlohmann::json {
            window.Restore();
            return {{"success", true}};
        });
        bridge.RegisterCommand("window.start_drag", [&window](const nlohmann::json&) -> nlohmann::json {
            window.StartDrag();
            return {{"success", true}};
        });
        bridge.RegisterCommand("window.start_resize",
            [&window](const nlohmann::json& args) -> nlohmann::json {
                window.StartResize(args.value("direction", std::string{}));
                return {{"success", true}};
            });
        bridge.RegisterCommand("window.close", [&window](const nlohmann::json&) -> nlohmann::json {
            window.Close();
            return {{"success", true}};
        });
        bridge.RegisterCommand("window.is_maximized",
            [&window](const nlohmann::json&) -> nlohmann::json {
                return {{"maximized", window.IsMaximized()}};
            });
        bridge.RegisterCommand("window.toggle_maximize",
            [&window](const nlohmann::json&) -> nlohmann::json {
                const bool was = window.IsMaximized();
                if (was) window.Restore();
                else window.Maximize();
                return {{"maximized", !was}};
            });

        silkit::ipc::RegisterCommands(router, instance.GetWindow(), settings, profiles, sessions);
    });

    silkit::LogInfo("Silkit 窗口已创建，主题=" + theme);
    const int rc = app.Run();

    router.Shutdown();
    sessions.Shutdown();
    settings.Flush();
    silkit::LogInfo("Silkit 退出");
    silkit::Logger::Instance().Shutdown();

    if (instance_mutex) CloseHandle(instance_mutex);
    return rc;
}
