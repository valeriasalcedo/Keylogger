#include <windows.h>
#include <string>
#include <vector>

bool startProcess(const std::string& exePath, const std::string& args = "") {
    STARTUPINFOA si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof(si);

    std::string cmd = "\"" + exePath + "\"";
    if (!args.empty()) cmd += " " + args;

    std::vector<char> buf(cmd.begin(), cmd.end());
    buf.push_back('\0');

    BOOL ok = CreateProcessA(
        NULL,
        buf.data(),   // <-- mutable
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi
    );

    if (ok) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return true;
    }

    std::string msg = "No se pudo iniciar:\n" + exePath;
    MessageBoxA(NULL, msg.c_str(), "Launcher", MB_ICONERROR);
    return false;
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    std::string appGui  = "C:\\Users\\Usuario\\Documents\\Keylogger\\output\\app_gui.exe";
    std::string logger  = "C:\\Users\\Usuario\\Documents\\Keylogger\\output\\keylogger.exe";

    startProcess(appGui);
    startProcess(logger);

    return 0;
}
